#define MAX_NAMES 20   
typedef char Str8[9];

struct nodeTag
{
   Str8 name;
   struct nodeTag *neighbor;
};
typedef struct nodeTag Node;

typedef struct
{
    int matrix[MAX_NAMES][MAX_NAMES];
    Str8 name[MAX_NAMES];
    int nameCount;
}AdjacencyMatrix;