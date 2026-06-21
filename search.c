Michael Walker
CS 398, Algorithms, Spring 2026

Final Project  - Trie Search Algorithm


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define LEN 26  // 26 letters in alphabet

typedef struct node  // the basic node structure of the trie
    {
    char letter;
    struct node *next[LEN];
    int index;
    } node;

int total_alloc = 0;
int total_nodes = 0;
int total_strings = 0;

// #define DEBUGGING

#ifdef DEBUGGING
#define DEBUG(n) n
#else
#define DEBUG(n)
#endif

// return values for search function
#define SUCCESS 0
#define FAILURE -1
#define NULLSTRING -2


char *convert(char *str)   // convert a string to a series of indices (1-based)
    {
    char *orig = str;

    while(*str)
        {
        if(isupper(*str))
            *str = *str - 'A' + 1;
        else
            *str = *str - 'a' + 1;
        str++;
        }
    return(orig);
    }

char mkchar(char *ch)   // convert an index back to a printable char
    {
    char chr = 0;

    if(*ch == 0)  // if null found
        return('!');

    chr = *ch + 'A' - 1;
    return(chr);
    }

// debugging routine - dumps a trie node to the screen.

int print_node(node *n)  // display a node contents
    {
    char ch[2] = {0, 0};
    int i = 0, found = 0;

    if(n->letter == 0)
        printf("Root ");
    if(n->index != 0)
        printf("Terminal ");
    printf("Node %p:\t{\n", n);
    printf("\tLetter: '%c'\n", n->letter);

    for(i = 0; i < LEN; i++)
        {
        if(n->next[i])  // if there's a pointer for this index,
            {
            ch[0] = i+1; 
            printf("\t'%c': -> %p\n", mkchar(ch), n->next[i]);
            found = 1;
            }
        }
    if(!found)
        printf("\tAll pointers blank\n");
    printf("\tIndex: %d\n", n->index);
    printf("\t}\n");

    return(0);
    }

// Search for a string in a trie, adding it, if it's not there
// - Warning, allocates memory.

int search_add(node *ptr, char *str)
    {
    node *new;  // temporary node pointer

    if(*str)    // if there is another character
        {
        if(!ptr->next[*str-1])   // but no next node exists,
            {
            if( (new = (node *) malloc(sizeof(node))) )  // try to allocate a new next node
                {  // success
                total_alloc += sizeof(node); total_nodes++; // keep track of nodes allocated
                memset(new, 0, sizeof(node));  // set the new node to all nulls
                ptr->next[*str-1] = new;  // direct the 'next' pointer to the new node
                new->letter = mkchar(str);  // add letter to next node
// print_node(ptr);  // show parent node after adding child
                }
            else  // report failure & abort
                {
                perror("Node allocation failed\n");
                exit(FAILURE);
                }
            }

        return(search_add(ptr->next[*str-1], str+1));  // repeat search at next node, using next char
        }
    else  // we've reached the end of the search string
        {
        if(ptr->index == 0)  // if the record has not been written before,
            {
            ptr->index = ++total_strings;  // point to the next available record
            //  ********** write record out here
            }
// print_node(ptr);  // show child node after adding index

        return(ptr->index);  // target string found; return associated index
        }
    }

// Central search algorithm - search for a string within a trie 

// returns positive index if string found and record allocated
// returns FAILURE (-1) if string not found
// returns SUCCESS if string found, but no record index detected
// returns NULLSTRING (-2) if no string searched for

int search(node *ptr, char *str)
    {
    static int first = 1;
    int ret = 0;

    if(*str == 0)  // if we've reached the end of the string,
        {
        if(first)  // and this was the first character
            return(NULLSTRING);  // we had a null search string
        else // this was not the first char, so:
            {
            if(ptr->index > 0)  // if a positive record index found, 
                return(ptr->index);  // return it
            else
                return(SUCCESS);  // end of string, but no record index
            }
        }
    // we're not at the end of the string yet; move to next char

    first = 0;  // no longer at start of string

// print_node(ptr);  // show child node

    if(ptr->next[*str-1]) // if there's a next node for the next char,
        ret = search(ptr->next[*str-1], str+1); // move to next node, and next character
    else
        ret = FAILURE;

    first = 1;

    return(ret);
    }

char *rand_str(int len)  // generate a random word of length 'len'
    {
    static char str[100];
    int i, random = 0;

    for(i = 0; i < len; i++)
        {
        random = (rand() % 26);
        str[i] = 'A' + random;
        }
    str[i] = 0;

    return(str);
    }

#define WORD_LEN 3  // word lengths can multiply REALLY fast!

node *root, tree;  // Starting root node if the search tree ************

int main(int argc, char **argv)
    {
    static char str1[20], str2[20];
    int i, j, k, ret = 0, num = 0;
    int rec_found = 0;
    int bad_strings = 0;
    int not_found = 0;

    srand((unsigned int)time(NULL));  // seed the random number generator

    if(argc < 2)
        {
        printf("Usage: %s  <number_searchs>\n", argv[0]);
        printf("\n(Recommended: 200 to 400 searches)\n\n");
        exit(0);
        }

    num = atoi(argv[1]); // get the command line args

    root = &tree;  // point to the root of the tree

    printf("\nBuilding search trie using %d randomly-chosen words of length %d\n\n", 
        (num * num), WORD_LEN);

    for(i = 0; i < (num * num); i++)
        {
        *str1 = 0;
        strcpy(str1, rand_str(WORD_LEN));
        ret = search_add(root, convert(str1));
        }

    printf("\nSuccessfully inserted %d words into tree\n\n", total_strings);

    printf("Performing %d searches of trie using randomly generated search words\n\n", num);

    for(j = 0; j < num; j++)
        {
        *str1 = 0;
        strcpy(str1, rand_str(WORD_LEN));
        ret = search(root, convert(str1));

        switch(ret)
            {
            case FAILURE:
                not_found++;
                break;
            case SUCCESS:
                rec_found++;
                break;
            case NULLSTRING:
                bad_strings++;
                break;
            default:
                rec_found++;
            }
        }

    printf("\nSuccessfully found %d words\n", rec_found);
    printf("Failed to find %d words\n\n", not_found);
//    printf("%d bad strings detected\n", bad_strings);
 
//    printf("\nBuilt %d nodes\n", total_nodes);
//    printf("Allocated %d bytes\n", total_alloc);

    exit(0);
    }
