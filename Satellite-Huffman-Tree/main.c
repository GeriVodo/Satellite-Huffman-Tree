#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct SatelliteNode {
    int freq;
    char name[50];
    struct SatelliteNode *left;
    struct SatelliteNode *right;
} SatelliteNode;

typedef struct MinHeap {
    int size;
    int capacity;
    SatelliteNode **array;
} MinHeap;

// core Functions

SatelliteNode* newNode(int freq, const char *name) {
    //allocates memory for a new node
    SatelliteNode* node = (SatelliteNode*)malloc(sizeof(SatelliteNode));
    // sets the node frequency
    node->freq = freq;
    // copies name string
    strncpy(node->name, name, 50 - 1);
    // adds the null terminator
    node->name[50 - 1] = '\0';
    node->left = NULL;
    node->right = NULL;
    return node;
}

// frees allocated memory
void freeTree(SatelliteNode *root) {
    if (root == NULL) return;
    // frees the left subtree
    freeTree(root->left);
    // frees the right subtree
    freeTree(root->right);
    //frees the current node
    free(root);
}

//search for a node in the tree and return it
SatelliteNode* findNodeByName(SatelliteNode* root, const char *name) {
    // if the current node is NULL return NULL
    if (root == NULL) return NULL;
    
    //if names match , return the current node
    if (strcmp(root->name, name) == 0) {
        return root;
    }
    
    // search in the left subtree
    SatelliteNode* left = findNodeByName(root->left, name);
    if (left) return left;
    
    //seach in the right subtree
    SatelliteNode* right = findNodeByName(root->right, name);
    if (right) return right;
    
    return NULL;
}

// MinHeap functions 

MinHeap* createMinHeap(int capacity) {
    //allocates memory for the heap structure 
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->size = 0;
    heap->capacity = capacity;
    //allocate memory for node array
    heap->array = (SatelliteNode**)malloc(capacity * sizeof(SatelliteNode*));
    return heap;
}

void swapNodes(SatelliteNode **a, SatelliteNode **b) {
    SatelliteNode *temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapify(MinHeap* heap, int index) {
    // initialize smallest as the root of subtree
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    // checks if left child is smaller than current smallest
    if (left < heap->size) {
        // first it compares frequencies 
        if (heap->array[left]->freq < heap->array[smallest]->freq ||
            (heap->array[left]->freq == heap->array[smallest]->freq &&
            //then if frequencies are equal it compares names by letters 
             strcmp(heap->array[left]->name, heap->array[smallest]->name) < 0)) {
            //initializes smallest as left
            smallest = left;
        }
    }

    // checks if right child is smaller than current smallest
    if (right < heap->size) {
        // first it compares frequencies
        if (heap->array[right]->freq < heap->array[smallest]->freq || 
            (heap->array[right]->freq == heap->array[smallest]->freq &&
            //then if frequencies are equal it compares names by letters   
             strcmp(heap->array[right]->name, heap->array[smallest]->name) < 0)) {
            //initializes smallest as right
            smallest = right;
        }
    }

    // if the smallest element is not the root, swap and heapify correctly
    if (smallest != index) {
        swapNodes(&heap->array[smallest], &heap->array[index]);
        minHeapify(heap, smallest);
    }
}

void buildMinHeap(MinHeap* heap) {
    // starts from the last parent node and heapify all nodes in reverse order
    for (int i = (heap->size - 1) / 2; i >= 0; --i) {
        minHeapify(heap, i);
    }
}

// extracts and removes the min root
SatelliteNode* extractMin(MinHeap* heap) {
    // stores the root node in temp
    SatelliteNode* temp = heap->array[0];
    // moves last element in the root position or the min root
    heap->array[0] = heap->array[heap->size - 1];
    // decrements size
    heap->size--;
    // restores heap
    minHeapify(heap, 0);
    // return the original min element
    return temp;
}

void insertMinHeap(MinHeap* heap, SatelliteNode* node) {
    // Increase the size of the heap
    int i = heap->size++;
    
    // Percolate up to find the correct position for the new node
    while (i > 0) {
        int parent = (i - 1) / 2;
        // Check if the current node's frequency is less than its parent's
        // or if frequencies are equal, compare names lexicographically
        if (node->freq > heap->array[parent]->freq ||
            (node->freq == heap->array[parent]->freq && 
             strcmp(node->name, heap->array[parent]->name) >= 0)) {
            break;  // Correct position found
        }
        // Move the parent down
        heap->array[i] = heap->array[parent];
        i = parent;
    }
    // Place the new node in its correct position
    heap->array[i] = node;
}

MinHeap* createAndBuildMinHeap(int freq[], char names[][50], int size) {
    // creates an empty heap with capacity of size elements
    MinHeap* heap = createMinHeap(size);
    // creates new nodes for the heaps
    for (int i = 0; i < size; ++i) {
        heap->array[i] = newNode(freq[i], names[i]);
    }
    // sets hip size
    heap->size = size;
    // builds the minheap structure
    buildMinHeap(heap);
    return heap;
}

// tree functions

int getHeight(SatelliteNode* root) {
    // empty tree has size 0
    if (root == NULL) return 0;
    // get height of left and right subtrees
    int leftHeight = getHeight(root->left);
    int rightHeight = getHeight(root->right);
    
    if (leftHeight > rightHeight) {
        return leftHeight + 1;
    } else {
        return rightHeight + 1;
    }
}

void printLevel(SatelliteNode* root, int level, int isFirst, FILE* fout) {
    if (root == NULL) return;
    if (level == 1) {
        // prints separator between each node except the first one
        if (!isFirst) fprintf(fout, " ");
        // prints frequency and name of node to the file
        fprintf(fout, "%d-%s", root->freq, root->name);
    }
    else if (level > 1) {
        // prints left subtree maintaining isFirst
        printLevel(root->left, level - 1, isFirst, fout);
        // prints right subtree, isFirst = 0 because it already printed left side
        printLevel(root->right, level - 1, 0, fout);
    }
}

void printLevelOrder(SatelliteNode* root, FILE* fout) {
    if (root == NULL) return;
    
    int height = getHeight(root); 
    for (int i = 1; i <= height; i++) {
        printLevel(root, i, 1, fout); 
        fprintf(fout, "\n"); 
    }
}
// cerinta 1

SatelliteNode* buildSatelliteTree(int freq[], char names[][50], int size) {
    SatelliteNode *left, *right, *top; //temporary node pointers
    // create and initialize a minheap with all input nodes
    MinHeap* heap = createAndBuildMinHeap(freq, names, size);

    
    while (heap->size > 1) { // continues until only root remains
        // extract the two nodes with the smallest frequencies
        left = extractMin(heap);
        right = extractMin(heap);

        // create new parent node with combined frequency
        char newName[50];
        strncpy(newName, left->name, 50 - 1);
        strncat(newName, right->name, 50 - strlen(newName) - 1);
        top = newNode(left->freq + right->freq, newName);
        // sets left and right child
        top->left = left;
        top->right = right;

        // inserts the new combined node in the heap
        insertMinHeap(heap, top);
    }

    // extract and return the final root node
    SatelliteNode* root = extractMin(heap);
    // frees up memory
    free(heap->array);
    free(heap);
    return root;
}

void cerinta1(const char *input_file, const char *output_file) {
    // open input file in read mode and output file in write
    FILE *fin = fopen(input_file, "r");
    FILE *fout = fopen(output_file, "w");
    
    if (!fin || !fout) {
        // Handle error if files couldn't be opened
        if (fin) fclose(fin);
        if (fout) fclose(fout);
        return;
    }
    
    // read number of satellites
    int n;
    fscanf(fin, "%d", &n);

    // array to store frequencies and names
    int freq[n];
    char names[n][50];

    // read frequency and name of each satellite 
    for (int i = 0; i < n; i++) {
        fscanf(fin, "%d %49s", &freq[i], names[i]);
    }
    
    // builds huffman satellite tree
    SatelliteNode* root = buildSatelliteTree(freq, names, n);
    // prints tree in level order to the output file
    printLevelOrder(root, fout);
    // frees allocated memory
    freeTree(root);
    
    // Close files
    fclose(fin);
    fclose(fout);
}

// cerinta 2

void decodeMessage(SatelliteNode* root, const char* path, char* result) {
    // start at root
    SatelliteNode* current = root;
    // track position
    int resultIndex = 0;

    // safety check  
    for (int i = 0; path[i] != '\0'; i++) {
        if (current == NULL) break;
        
        // if zero move to left child
        if (path[i] == '0') {
            current = current->left;
            // if 1 move to right
        } else if (path[i] == '1') {
            current = current->right;
        }

        // if both children are null we have found a word
        if (current && current->left == NULL && current->right == NULL) {
            if (resultIndex != 0) {
                result[resultIndex++] = ' '; // add space between nodes
            }

            int length = strlen(current->name);
            // copies the leaf nodes name to the result buffer
            strncpy(&result[resultIndex], current->name, length);
            resultIndex += length;
            // reset to root for next word
            current = root;
        }
    }
    // adds the terminator to the string
    result[resultIndex] = '\0';
}

void cerinta2(const char *input_file, const char *output_file) {
    // open input file in read mode and output file in write
    FILE *fin = fopen(input_file, "r");
    FILE *fout = fopen(output_file, "w");
    
    // read number of satellites
    int n;
    fscanf(fin, "%d", &n);

    // array to store frequencies and names
    int freq[n];
    char names[n][50];

    // read frequency and name of each satellite 
    for (int i = 0; i < n; i++) {
        fscanf(fin, "%d %49s", &freq[i], names[i]);
    }
    
    //build huffman tree 
    SatelliteNode* root = buildSatelliteTree(freq, names, n);

    // reads number of messages to decode
    int m;
    fscanf(fin, "%d", &m);
    // clears leftover newline
    char dummy[10];
    fgets(dummy, 10, fin);

    for (int i = 0; i < m; i++) {
        char path[1001];
        // reads message
        if (!fgets(path, 1001, fin)) break; 
        // removes newline
        path[strlen(path)-1] = '\0';

        char result[1001] = {0};
        // decode message into words
        decodeMessage(root, path, result);
        // write words in output file
        fprintf(fout, "%s\n", result); 
    }

    // frees memory
    freeTree(root);
    fclose(fin);
    fclose(fout);
}

// cerinta 3

bool findPathToSatellite(SatelliteNode* root, const char *target, char *path, int depth) {
    if (root == NULL) return false;
    // finds satellite
    if (strcmp(root->name, target) == 0) {
        // add null terminator to string
        path[depth] = '\0';
        return true;
    }
    
    // searches left branch
    path[depth] = '0';
    if (findPathToSatellite(root->left, target, path, depth + 1)) {
        return true;
    }
    // searches right branch
    path[depth] = '1';
    if (findPathToSatellite(root->right, target, path, depth + 1)) {
        return true;
    }
    // if not found
    return false;
}

void cerinta3(const char *input_file, const char *output_file) {
    // open input file in read mode and output file in write
    FILE *fin = fopen(input_file, "r");
    FILE *fout = fopen(output_file, "w");
    
    // reads numeber of satellites
    int n;
    fscanf(fin, "%d", &n);

    int freq[n];
    char names[n][50];
    
    // reads frequency and name for each satellite
    for (int i = 0; i < n; i++) {
        fscanf(fin, "%d %49s", &freq[i], names[i]);  
    }
    // creates huffman tree
    SatelliteNode* root = buildSatelliteTree(freq, names, n);

    int m;
    fscanf(fin, "%d", &m);
    // clears newline
    char dummy[10];
    fgets(dummy, 10, fin);
    
    // reads each satellie name to encode
    for (int i = 0; i < m; i++) {
        char name[50];
        if (!fgets(name, 50, fin)) break;
        //removes newline
        name[strlen(name)-1] = '\0';
        
        // initialize buffer
        char path[1001] = {0};
        if (findPathToSatellite(root, name, path, 0)) {
            // write path in output
            fprintf(fout, "%s", path);
        }
    }
    // adds final newline
    fprintf(fout, "\n");

    // frees allocated memory
    freeTree(root);
    fclose(fin);
    fclose(fout);
}

// cerinta 4

SatelliteNode* findLCA(SatelliteNode* root, const char *name1, const char *name2) {
    if (root == NULL) return NULL;
    
    // if current nodes match names returns this node
    if (strcmp(root->name, name1) == 0 || strcmp(root->name, name2) == 0) {
        return root;
    }
    
    // seaches left and right subtree
    SatelliteNode* left = findLCA(root->left, name1, name2);
    SatelliteNode* right = findLCA(root->right, name1, name2);
    // if both nodes returned non-NULL , current node is LCA
    if (left && right) return root;
    // if only one subtree found a target return the result
    if (left != NULL) {
        return left;
    } else {
        return right;
}
}

void cerinta4(const char *input_file, const char *output_file) {
    // opens input and output file 
    FILE *fin = fopen(input_file, "r");
    FILE *fout = fopen(output_file, "w");
    
    // reads number of satellites
    int n;
    fscanf(fin, "%d", &n);

    int freq[n];
    char names[n][50];
    // reads data of each satellite
    for (int i = 0; i < n; i++) {
        fscanf(fin, "%d %49s", &freq[i], names[i]);
    }
    // builds the treee
    SatelliteNode* root = buildSatelliteTree(freq, names, n);

    
    int m;
    fscanf(fin, "%d", &m);
    char dummy[10];
    // clears newline after reading m
    fgets(dummy, 10, fin);
    // reads name 
    char satelliteNames[m][50];
    for (int i = 0; i < m; i++) {
        if (!fgets(satelliteNames[i], 50, fin)) break; 
        //removes newline
        satelliteNames[i][strlen(satelliteNames[i])-1] = '\0';
    }

    // finds lowest common ancestor 
    SatelliteNode* lca = findNodeByName(root, satelliteNames[0]);
    for (int i = 1; i < m && lca != NULL; i++) {
        SatelliteNode* current = findNodeByName(root, satelliteNames[i]);
        if (current == NULL) {
            lca = NULL;
            break;
        }
        
        // updates lca by checking left and right subtrees
        SatelliteNode* temp = root;
        while (temp != NULL) {
            if (findNodeByName(temp->left, lca->name) && findNodeByName(temp->left, current->name)) {
                temp = temp->left;
            } else if (findNodeByName(temp->right, lca->name) && findNodeByName(temp->right, current->name)) {
                temp = temp->right;
            } else {
                break;
            }
        }
        // new lca
        lca = temp;
    }

    // check if lca exists
    if (lca != NULL) {
        // checks if lca is a query satelite
        bool isInputNode = false;
        for (int i = 0; i < m; i++) {
            if (strcmp(lca->name, satelliteNames[i]) == 0) {
                isInputNode = true;
                break;
            }
        }
        
        // lca is a queried satellite
        if (isInputNode) {
            // create a min heap to sort leaves
            MinHeap* heap = createMinHeap(n);
            for (int i = 0; i < n; i++) {
                SatelliteNode* node = findNodeByName(root, names[i]);
                // if a node is a life adds it to heap for sorting
                if (node->left == NULL && node->right == NULL) { 
                    insertMinHeap(heap, node);
                }
            }
            
            // prints all the names sorted( puts them in the output file)
            while (heap->size > 0) {
                SatelliteNode* node = extractMin(heap);
                fprintf(fout, "%s", node->name);
            }
            fprintf(fout, "\n");
            free(heap->array);
            free(heap);
        } else {
            // prints lca's name
            fprintf(fout, "%s\n", lca->name);
        }
    } else {
        // prints newline
        fprintf(fout, "\n");
    }
    
    // frees allocated memory
    freeTree(root);
    fclose(fin);
    fclose(fout);
}

// main function

int main(int argc, char *argv[]) {
    // checks command line arguments
    if (argc != 4) {
        fprintf(stderr, "Usage: %s [ -c1 | -c2 | -c3 | -c4 ] [input_file] [output_file]\n", argv[0]);
        return 1;
    }

    char *option = argv[1];
    char *input_file = argv[2];
    char *output_file = argv[3];

    if (strcmp(option, "-c1") == 0) {
        cerinta1(input_file, output_file);
    } else if (strcmp(option, "-c2") == 0) {
        cerinta2(input_file, output_file);
    } else if (strcmp(option, "-c3") == 0) {
        cerinta3(input_file, output_file);
    } else if (strcmp(option, "-c4") == 0) {
        cerinta4(input_file, output_file);
    } else {
        fprintf(stderr, "Invalid option: %s\n", option);
        return 1;
    }
    return 0;
}