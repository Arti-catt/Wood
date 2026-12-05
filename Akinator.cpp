#define TREE_DEBUG
#include "Tree.h"
#include "Stack.h"

typedef char *elem_t;

const char *tree_file_name = "in.txt";

void Akinator();
void AkinatorDefinition(Forest *tree);
void TreeSearch(Forest *tree, Tree_node_t *node, Stack_t *stk, const char *name, bool *finded);

void AkinatorQuest(Forest *tree, Tree_node_t *current_node);
Tree_node_t *NodeFromAnswer(Tree_node_t *node, const char *answer);
void AkinatorsVerdict(Forest *tree, Tree_node_t *current_node, char *answer);
void ConnectNewBranch(Forest *tree, Tree_node_t *current_node, const char *answer, const char *second_answer);

int main()
{
    Forest tree = {};
    TreeInit(&tree, "");
    FILE *read_file  = fopen(tree_file_name, "r");
    GONDON(read_file)

    tree.root = Chitalochka_Str(&tree, NULL, read_file);

    fclose(read_file);

    // AkinatorQuest(&tree, tree.root);
    AkinatorDefinition(&tree);

    Dump(&tree, tree.root, BASE LOCAL_ARGS);

    // TreePrint(&tree, tree.root);
    TreeDestroy(&tree);
    return 0;
}

void AkinatorDefinition(Forest *tree)
{
    GONDON(tree)

    Stack_t stk = {};
    StackInit(&stk, 100);
    char *name = (char *) calloc(_word_len_, sizeof(char));
    GONDON(name)

    printf("Enter a name of the character:\n");
    scanf("%[^\n]", name);
    getc(stdin);

    bool finded = false;
    TreeSearch(tree, tree->root, &stk, name, &finded);
    if (finded) {
        printf("There are parametres of your character:\n");
        while (stk.size > 0) {
            printf("%s\n", StackPop(&stk));
        }
    }
    else
        printf("This character is undefined\n");
    StackDestroy(&stk);
}

void TreeSearch(Forest *tree, Tree_node_t *node, Stack_t *stk, const char *name, bool *finded)
{
    GONDON(tree)
    GONDON(stk)
    if (*finded)
        return;
    if (node == NULL)
        return;

    // if (node->parent == NULL)
        // ;
    // else if (node->parent->left == node)
        // StackPush(stk, "");
    // else
        // StackPush(stk, "Ne ");
    if (strcmp(node->value, name) == 0) {
        *finded = true;
        return;
    }
    StackPush(stk, node->value);
    TreeSearch(tree, node->left, stk, name, finded);
    if (!(*finded)) {
        StackPop(stk);
        // StackPop(stk);
    }
    TreeSearch(tree, node->right, stk, name, finded);
}

void AkinatorQuest(Forest *tree, Tree_node_t *current_node)
{
    GONDON(tree)
    GONDON(current_node)

    static char *answer = (char *) calloc(_word_len_, sizeof(char));
    GONDON(answer)

    printf("%s?\n", current_node->value);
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

    printf("Chem %s otlichaetsa ot %s?\n", answer, current_node->value);
    scanf("%[^\n]", second_answer);
    getc(stdin);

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