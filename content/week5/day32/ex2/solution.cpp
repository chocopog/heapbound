#include <string>
using namespace std;

bool hidden(const string& word, const string& text) {
    size_t i = 0, j = 0;  // i walks through text, j through word
    while (i < text.size() && j < word.size()) {
        if (text[i] == word[j]) j++;
        i++;
    }
    return j == word.size();
}
