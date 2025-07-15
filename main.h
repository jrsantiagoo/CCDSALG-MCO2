#define MAX_NAMES 20   
typedef char Str8[9];

typedef struct nodeTag Node;  // forward declaration

typedef struct neighborTag {
    Node *node;
    struct neighborTag *next;
} Neighbor;

struct nodeTag {
    Str8 name;
    Neighbor *neighbors;
};

typedef struct
{
    int matrix[MAX_NAMES][MAX_NAMES];
    Str8 name[MAX_NAMES];
    int nameCount;
}AdjacencyMatrix;