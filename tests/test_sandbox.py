"""Attacks the real runner container. Run with ./heapbound test"""
from concurrent.futures import ThreadPoolExecutor

import pytest

from app import runner_client

HEAD = "#include <bits/stdc++.h>\n#include <unistd.h>\n#include <sys/socket.h>\n#include <signal.h>\nusing namespace std;\n"


def go(body, inputs=("",)):
    return runner_client.run({"solution.cpp": HEAD + "int main(){" + body + "}"},
                             "solution.cpp", list(inputs))


ATTACKS = {
    "infinite loop": ("volatile int x=0; while(true) x=1;", "timeout"),
    "sleeping": ("sleep(60);", "timeout"),
    "endless output": ('while(true) cout<<"spam spam\\n";', "output_limit"),
    "one huge allocation": ("vector<char> v(2000000000,1); cout<<v.size();", "memory_limit"),
    "growing allocation": ("vector<char*> v; while(true){char*p=new char[1<<20]; memset(p,1,1<<20); v.push_back(p);}", "memory_limit"),
    "out of bounds": ("vector<int> v(3); int i=5; cout<<v.data()[i];", "crash"),
    "signed overflow": ("int x=INT_MAX; cin.get(); x+=1; cout<<x;", "crash"),
    "endless recursion": ("function<int(int)> f=[&](int n){return f(n+1)+1;}; cout<<f(0);", "crash"),
}


@pytest.mark.parametrize("name", ATTACKS)
def test_attack_is_stopped(name):
    body, expected = ATTACKS[name]
    result = go(body)
    assert result["compile"]["ok"], result["compile"]["stderr"]
    assert result["runs"][0]["status"] == expected, result["runs"][0]


def test_fork_bomb_does_not_hurt_later_jobs():
    go("while(true) fork();")
    with ThreadPoolExecutor(4) as pool:
        after = list(pool.map(lambda _: go('cout<<"alive";'), range(8)))
    assert [r["runs"][0]["stdout"] for r in after] == ["alive"] * 8


def test_escaped_child_is_killed():
    go("if(fork()==0){setsid(); while(true){}}")
    result = go("int n=0; for(auto&p:filesystem::directory_iterator(\"/proc\")){if(!isdigit(p.path().filename().string()[0]))continue; ifstream f(p.path()/\"comm\"); string s; if(f>>s && s==\"program\")n++;} cout<<n;")
    assert result["runs"][0]["stdout"] == "1"


def test_no_network_no_server_access():
    result = go('ifstream f("/run/heapbound/runner.sock"); cout<<socket(AF_INET,SOCK_STREAM,0)*0;'
                'ifstream n("/proc/net/route"); string s; int lines=0; while(getline(n,s))lines++; cout<<lines<<access("/run/heapbound/runner.sock",R_OK)<<kill(1,SIGKILL)<<getuid();')
    out = result["runs"][0]["stdout"]
    assert out.startswith("01-1-120"), out


def test_many_jobs_at_once():
    with ThreadPoolExecutor(8) as pool:
        results = list(pool.map(lambda i: go("int a; cin>>a; cout<<a*2;", [f"{i}\n"]), range(12)))
    assert [r["runs"][0]["stdout"] for r in results] == [str(i * 2) for i in range(12)]


def test_compile_error_is_reported():
    result = runner_client.run({"solution.cpp": "int main(){ int x = 5 return x; }"}, "solution.cpp", [""])
    assert not result["compile"]["ok"] and "error" in result["compile"]["stderr"]
