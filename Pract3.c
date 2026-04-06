#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26

struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    int isEndOfWord;
};

struct TrieNode* createNode() {
    struct TrieNode* node = (struct TrieNode*)malloc(sizeof(struct TrieNode));
    node->isEndOfWord = 0;

    for (int i = 0; i < ALPHABET_SIZE; i++)
        node->children[i] = NULL;

    return node;
}

void insert(struct TrieNode* root, char *word) {
    struct TrieNode* temp = root;

    for (int i = 0; word[i] != '\0'; i++) {
        char ch = tolower(word[i]);

        if (ch < 'a' || ch > 'z')
            continue;

        int index = ch - 'a';

        if (temp->children[index] == NULL)
            temp->children[index] = createNode();

        temp = temp->children[index];
    }

    temp->isEndOfWord = 1;
}

int search(struct TrieNode* root, char *word) {
    struct TrieNode* temp = root;

    for (int i = 0; word[i] != '\0'; i++) {
        char ch = tolower(word[i]);

        if (ch < 'a' || ch > 'z')
            continue;

        int index = ch - 'a';

        if (temp->children[index] == NULL)
            return 0;

        temp = temp->children[index];
    }

    return (temp != NULL && temp->isEndOfWord);
}

int main() {
    struct TrieNode* root = createNode();

    char words[][20] = {
        "and","bat","ball","book","cot","cotton",
        "internet","interview","joy","job",
        "king","lion","man","mango","manage"
    };

    int n = sizeof(words) / sizeof(words[0]);

    for (int i = 0; i < n; i++)
        insert(root, words[i]);

    char key[20];

    printf("Enter word to search: ");
    scanf("%s", key);

    if (search(root, key))
        printf("Word Found\n");
    else
        printf("Word Not Found\n");

    return 0;
}
