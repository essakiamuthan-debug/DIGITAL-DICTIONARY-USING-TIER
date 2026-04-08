#include <iostream>
#include <unordered_map>
using namespace std;

// Trie Node
struct TrieNode {
    unordered_map<char, TrieNode*> children;
    bool isEnd;
    string meaning;

    TrieNode() {
        isEnd = false;
        meaning = "";
    }
};

class Trie {
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    // Insert word
    void insert(string word, string meaning) {
        TrieNode* node = root;

        for (char c : word) {
            // FIX: use find() instead of []
            if (node->children.find(c) == node->children.end()) {
                node->children[c] = new TrieNode();
            }
            node = node->children[c];
        }

        node->isEnd = true;
        node->meaning = meaning;

        cout << "✅ Word inserted successfully!\n";
    }

    // Search word
    void search(string word) {
        TrieNode* node = root;

        for (char c : word) {
            if (node->children.find(c) == node->children.end()) {
                cout << "❌ Word not found!\n";
                return;
            }
            node = node->children[c];
        }

        if (node->isEnd)
            cout << "📖 Meaning: " << node->meaning << endl;
        else
            cout << "❌ Word not found!\n";
    }

    // Suggestions helper
    void suggestions(TrieNode* node, string prefix) {
        if (node->isEnd)
            cout << "👉 " << prefix << endl;

        for (auto &it : node->children) {
            suggestions(it.second, prefix + it.first);
        }
    }

    // Autocomplete
    void autocomplete(string prefix) {
        TrieNode* node = root;

        for (char c : prefix) {
            if (node->children.find(c) == node->children.end()) {
                cout << "❌ No suggestions found!\n";
                return;
            }
            node = node->children[c];
        }

        cout << "🔍 Suggestions:\n";
        suggestions(node, prefix);
    }

    // Delete word (simple version)
    bool deleteWord(TrieNode* node, string word, int depth = 0) {
        if (!node) return false;

        if (depth == word.size()) {
            if (!node->isEnd) return false;

            node->isEnd = false;
            return node->children.empty();
        }

        char c = word[depth];
        if (node->children.find(c) == node->children.end())
            return false;

        bool shouldDeleteChild = deleteWord(node->children[c], word, depth + 1);

        if (shouldDeleteChild) {
            delete node->children[c];
            node->children.erase(c);

            return !node->isEnd && node->children.empty();
        }

        return false;
    }

    void remove(string word) {
        if (deleteWord(root, word))
            cout << "✅ Word deleted successfully!\n";
        else
            cout << "❌ Word not found or cannot delete!\n";
    }
};

// MAIN FUNCTION
int main() {
    Trie dict;

    // Preloaded words
    dict.insert("apple", "A fruit");
    dict.insert("app", "Short for application");
    dict.insert("bat", "An animal");
    dict.insert("ball", "A round object");

    int choice;
    string word, meaning;

    while (true) {
        cout << "\n===== DIGITAL DICTIONARY =====\n";
        cout << "1. Insert Word\n";
        cout << "2. Search Word\n";
        cout << "3. Autocomplete\n";
        cout << "4. Delete Word\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter word: ";
            cin >> word;
            cout << "Enter meaning: ";
            cin.ignore();
            getline(cin, meaning);
            dict.insert(word, meaning);
            break;

        case 2:
            cout << "Enter word: ";
            cin >> word;
            dict.search(word);
            break;

        case 3:
            cout << "Enter prefix: ";
            cin >> word;
            dict.autocomplete(word);
            break;

        case 4:
            cout << "Enter word to delete: ";
            cin >> word;
            dict.remove(word);
            break;

        case 5:
            cout << "👋 Exiting...\n";
            return 0;

        default:
            cout << "❌ Invalid choice!\n";
        }
    }
}
