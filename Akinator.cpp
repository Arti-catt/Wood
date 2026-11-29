#define TREE_DEBUG
#include "Tree.h"

typedef char *elem_t;

const char *tree_file_name = "in.txt";

void Akinator();
void AkinatorQuest(Forest *tree, Tree_node_t *current_node);
Tree_node_t *NodeFromAnswer(Tree_node_t *node, const char *answer);
void AkinatorsVerdict(Forest *tree, Tree_node_t *current_node, char *answer);
void ConnectNewBranch(Forest *tree, Tree_node_t *current_node, const char *answer, const char *second_answer);

void DumpTNT();     // TODO:
void TreeVerify();  // TODO:

int main()
{
    Forest tree = {};
    TreeInit(&tree, "");
    FILE *read_file  = fopen(tree_file_name, "r");
    GONDON(read_file)

    tree.root = Chitalochka_Str(&tree, NULL, read_file);

    fclose(read_file);

    AkinatorQuest(&tree, tree.root);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    // LinkRight(&tree, tree.root, "zizn zanesla evo na 3 bukvi after 11 class?");

    // TreePrint(&tree, tree.root);
    TreeDestroy(&tree);
    return 0;
}

void Akinator()
{

}

void AkinatorQuest(Forest *tree, Tree_node_t *current_node)
{
    GONDON(tree)
    GONDON(current_node)

    static char *answer = (char *) calloc(_word_len_, sizeof(char));
    GONDON(answer)

    printf("%s\n", current_node->value);
    scanf("%s", answer);
    getc(stdin);    // Skip \n in the end of the string

    Tree_node_t *new_node = NodeFromAnswer(current_node, answer);

    (new_node) ? AkinatorQuest(tree, new_node) : AkinatorsVerdict(tree, current_node, answer);
}

Tree_node_t *NodeFromAnswer(Tree_node_t *node, const char *answer)
{
    GONDON(node)
    GONDON(answer)

    if (strcmp(answer, "yes") == 0)
        return node->left;
    return node->right;
}

void AkinatorsVerdict(Forest *tree, Tree_node_t *current_node, char *answer)
{
    GONDON(tree)
    GONDON(current_node)
    GONDON(answer)

    if (strcmp(answer, "yes") == 0) {
        printf("I win as always, my brother\n");
        return;
    }
    printf("A kto eto?\n");

    scanf("%[^\n]", answer);
    getc(stdin);

    char second_answer[_word_len_] = "";

    printf("Chem %s otlichaetsa ot %s\n", answer, current_node->value);
    scanf("%[^\n]", second_answer);
    getc(stdin);
    strncat(answer, "?", 2);
    strncat(second_answer, "?", 2);

    ConnectNewBranch(tree, current_node, answer, second_answer);
    WritePreorder(tree);
}

void WritePreorder(Forest *tree)
{
    GONDON(tree)

    FILE *add_file  = fopen(tree_file_name, "w");
    GONDON(add_file)

    TreePrint(tree, tree->root, add_file);

    fclose(add_file);
    // Dump(tree, tree->root, BASE LOCAL_ARGS);
}

void ConnectNewBranch(Forest *tree, Tree_node_t *current_node, const char *answer, const char *second_answer)
{
    GONDON(tree)
    GONDON(answer)
    GONDON(second_answer)

    LinkRight(tree, current_node->parent, second_answer);
    LinkLeft(tree, current_node->parent->right, answer);
    LinkRight(tree, current_node->parent->right, current_node->value);
    DeleteTNT(tree, current_node);
}