#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Book {
    string title;
    string author;
    Book* next;
    Book(string t, string a) : title(t), author(a), next(NULL) {}
};

struct BSTNode {
    string isbn;
    Book* books;
    BSTNode* left;
    BSTNode* right;
    BSTNode(string id) : isbn(id), books(NULL), left(NULL), right(NULL) {}
};

class BookSystem {
private:
    BSTNode* root;
    
    BSTNode* insert(BSTNode* node, string isbn, string title, string author) {
        if (!node) {
            node = new BSTNode(isbn);
            node->books = new Book(title, author);
            return node;
        }
        if (isbn < node->isbn) {
            node->left = insert(node->left, isbn, title, author);
        } else if (isbn > node->isbn) {
            node->right = insert(node->right, isbn, title, author);
        } else {
            Book* newBook = new Book(title, author);
            newBook->next = node->books;
            node->books = newBook;
        }
        return node;
    }
    
    BSTNode* findMin(BSTNode* node) {
        while (node->left) node = node->left;
        return node;
    }
    
    BSTNode* deleteNode(BSTNode* node, string isbn) {
        if (!node) return NULL;
        if (isbn < node->isbn) {
            node->left = deleteNode(node->left, isbn);
        } else if (isbn > node->isbn) {
            node->right = deleteNode(node->right, isbn);
        } else {
            if (!node->left) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* temp = findMin(node->right);
            node->isbn = temp->isbn;
            node->books = temp->books;
            node->right = deleteNode(node->right, temp->isbn);
        }
        return node;
    }
    
    BSTNode* search(BSTNode* node, string isbn) {
        if (!node || node->isbn == isbn) return node;
        if (isbn < node->isbn) return search(node->left, isbn);
        return search(node->right, isbn);
    }
    
public:
    BookSystem() : root(NULL) {}
    
    void insertBook(string isbn, string title, string author) {
        root = insert(root, isbn, title, author);
    }
    
    void deleteBook(string isbn) {
        root = deleteNode(root, isbn);
    }
    
    Book* searchBook(string isbn) {
        BSTNode* node = search(root, isbn);
        return node ? node->books : NULL;
    }
    
    vector<string> getTitles(vector<string> isbns) {
        vector<string> titles;
        for (int i = 0; i < isbns.size(); i++) {
            string isbn = isbns[i];
            Book* book = searchBook(isbn);
            if (book) titles.push_back(book->title);
        }
        return titles;
    }
};

int main() {
    BookSystem system;
    
    system.insertBook("123", "Book1", "Author1");
    system.insertBook("456", "Book2", "Author2");
    system.insertBook("789", "Book3", "Author3");
    
    Book* found = system.searchBook("456");
    if (found) cout << "Found: " << found->title << endl;
    
    vector<string> isbns;
    isbns.push_back("123");
    isbns.push_back("789");
    vector<string> titles = system.getTitles(isbns);
    for (int i = 0; i < titles.size(); i++) {
        string title = titles[i];
        cout << title << endl;
    }
    
    system.deleteBook("456");
    
    return 0;
}