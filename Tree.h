#include "Library.h"

typedef char *elem_t;

#ifdef TREE_DEBUG
    #define DEBUG(...) __VA_ARGS__
#else
    #define DEBUG(...)
#endif

#define FOLDER_NAME     "DumpPictures"
#define DUMP_FILE       "TreeDump.html"
#define DOT_FILE_NAME   "Tree.dot"

#define LOCAL_PARS , const char *function, const char *file, int line
#define LOCAL_ARGS , __FUNCTION__, __FILE__, __LINE__

#define GONDON(condition)                                                               \
    if (!(condition)) {                                                                 \
        fprintf(stderr, "Function: %s, file: %s:%d\nGONDON %sHELP%s YOU\n",             \
            __FUNCTION__, __FILE__, __LINE__, RED, RES);                                \
        abort();                                                                        \
    }

const int _len_command_ = 100;
const int _word_len_    = 100;

enum Size {
    LEFT  = 0,
    RIGHT = 1,
};

enum Parametres {
    BEFORE = 0,
    AFTER  = 1,
    BASE   = 2,
};

struct ErrMessages {
    int number;
    const char *message;
};

struct Tree_node_t {
    elem_t       value;
    unsigned long hash;
    Tree_node_t *left;
    Tree_node_t *right;
    Tree_node_t *parent;
    ssize_t      root_dist;
};

struct Forest {
    Tree_node_t *root;
    ssize_t      depth;

    ErrMessages *err_list;
    int err;

    size_t count_pict;
    char   command[_len_command_];
    char   picture_name[_len_command_];
};

unsigned long CalcHash_djb(const char *word);

void TreeInit(Forest *tree, const char *value);
ErrMessages *StructsErrCreator();

Tree_node_t *NewTNT();
void LinkRight(Forest *tree, Tree_node_t *parent, const char *value);
void LinkLeft(Forest *tree, Tree_node_t *parent, const char *value);
void Link(Forest *tree, Tree_node_t *parent, const char *value, int mode);
void DeleteTNT(Forest *tree, Tree_node_t *node);
void TreeDestroy(Forest *tree);

int TreeVerify(Forest *tree, int mode LOCAL_PARS);
void RecVerify(Forest *tree, Tree_node_t *node);
void ErrorShredder(Forest *tree);

void TreePrint(Forest *tree, const Tree_node_t *node, FILE *file_out);
void TreeRecPrint(Forest *tree, const Tree_node_t *node, FILE *file_out);
void WritePreorder(Forest *tree);

void CommandsCreator(Forest *tree);

Tree_node_t *Chitalochka_Str(Forest *tree, Tree_node_t *parent, FILE *read_file);
void SkipSymbols(FILE *read_file);

void Dump(Forest *tree, Tree_node_t *node, int mode LOCAL_PARS);
void DumpState(int mode);

void DumpPicture(Forest *tree, Tree_node_t *node);
void WriteGeneralPart(FILE *graph_file);
void NodesCreator(Forest *tree, Tree_node_t *node, FILE *graph_file, size_t *index);
void CreateLeftNode(Forest *tree, Tree_node_t *node, FILE *graph_file, size_t *index);
void CreateRightNode(Forest *tree, Tree_node_t *node, FILE *graph_file, size_t *index);

void AddBackgroundPicture(FILE *file_html);

void CommandsPreparation(Forest *tree);
void ClearNameEnd(char *graph_name, int symbol);