#define MAX_NAMES 20   
typedef char Str8[9];

typedef struct nodeTag
{
   Str8 name;
   struct nodeTag *neighbor;
}Node;


typedef struct
{
    int matrix[MAX_NAMES][MAX_NAMES];
    Str8 name[MAX_NAMES];
    int nameCount;
}AdjacencyMatrix;