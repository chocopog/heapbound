#include <string>
#include <vector>
using namespace std;

bool shuffledInside(const string& word, const string& text) {
    vector<int> need(26, 0), window(26, 0);
    for (char c : word) need[c - 'a']++;
    size_t k = word.size();
    for (size_t i = 0; i < text.size(); i++) {
        window[text[i] - 'a']++;
        if (i >= k) window[text[i - k] - 'a']--;
        if (window == need) return true;
    }
    return false;
}
