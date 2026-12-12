#define TREE_DEBUG
#include "Tree.h"
#include "Stack.h"

typedef char *elem_t;

const char *tree_file_name = "in.txt";
const int stk_size = 100;

struct PersInfo {
    char *answer;
    unsigned long hash;
    bool *path;
    size_t index;
    bool finded;
};

void Akinator(Forest *tree);
void PersInit(Forest *tree, PersInfo *pers);
void PersDestroy(PersInfo *pers);

void AkinatorDefinition(Forest *tree);
void TreeSearch(Forest *tree, Tree_node_t *node, Stack_t *stk, PersInfo *pers);

void AkinatorQuest(Forest *tree, Tree_node_t *current_node);
bool PositiveAnswer(Tree_node_t *node, char *answer);
void AkinatorsVerdict(Forest *tree, Tree_node_t *current_node, char *answer, bool pos_ans);
void ConnectRightBranch(Forest *tree, Tree_node_t *current_node, const char *answer, const char *second_answer);
void ConnectLeftBranch(Forest *tree, Tree_node_t *current_node, const char *answer, const char *second_answer);

void AkinatorComparation(Forest *tree, Tree_node_t *current_node);
void PrintCompResults(PersInfo *first_pers, PersInfo *second_pers, Stack_t *stk1, Stack_t *stk2);
void PrintFeatures(Stack_t *stk, PersInfo *pers);

unsigned long GetAns(char **answer);

int main()
{
    Forest tree = {};
    TreeInit(&tree, "");
    FILE *read_file  = fopen(tree_file_name, "r");
    GONDON(read_file)

    tree.root = Chitalochka_Str(&tree, NULL, read_file);
    fclose(read_file);

    Akinator(&tree);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    TreeDestroy(&tree);
    return 0;
}

void Akinator(Forest *tree)
{
    printf("%zu\n", tree->depth);
    while (true) {
        printf("Выберите режим:\n"
               "-Игра(1)\n"
               "-Определение(2)\n"
               "-Сравнение(3)\n"
               "-Выход(4)\n");
        int ans = 0;
        scanf("%d", &ans);
        getc(stdin);
        switch (ans) {
            case  1: AkinatorQuest(tree, tree->root);        break;
            case  2: AkinatorDefinition(tree);               break;
            case  3: AkinatorComparation(tree, tree->root);  break;
            case  4: return;
            default: printf("\n%s(Введите цифру от 1 до 4)%s\n", RED, RES);
        }
        printf("\n");
    }
}

unsigned long GetAns(char **answer)
{
    GONDON(answer)
    scanf("%[^\n]", *answer);
    getc(stdin);
    return CalcHash_djb(*answer);
}

void AkinatorDefinition(Forest *tree)
{
    GONDON(tree)
    Stack_t stk = {};
    StackInit(&stk, stk_size);

    PersInfo pers = {};
    printf("Введите имя персонажа:\n");
    PersInit(tree, &pers);
    TreeSearch(tree, tree->root, &stk, &pers);
    if (pers.finded) {
        printf("%sВот характеристики:%s\n", GREEN, RES);
        PrintFeatures(&stk, &pers);
    }
    else
        printf("%sНет такого персонажа%s\n", RED, RES);
    StackDestroy(&stk);
    PersDestroy(&pers);
}

void TreeSearch(Forest *tree, Tree_node_t *node, Stack_t *stk, PersInfo *pers)
{
    GONDON(tree)
    GONDON(stk)
    if (pers->finded)
        return;
    if (node == NULL)
        return;
    if (node->hash == pers->hash) {
        pers->index++;
        if (node->parent->left == node) pers->path[pers->index] = true;
        pers->finded = true;
        return;
    }
    TreeSearch(tree, node->left, stk, pers);
    TreeSearch(tree, node->right, stk, pers);
    if (!pers->finded)
        return;
    StackPush(stk, node->value);
    if (node->parent == NULL) {
        // printf("HERE\n");
        return;
    }
    pers->index++;
    if (node->parent->left == node) pers->path[pers->index] = true;
}

void AkinatorQuest(Forest *tree, Tree_node_t *current_node)
{
    GONDON(tree)
    GONDON(current_node)
    static char *answer = (char *) calloc(_word_len_, sizeof(char));
    GONDON(answer)

    printf("%s?\n", current_node->value);
    GetAns(&answer);    // Skip \n in the end of the string

    bool pos_ans = PositiveAnswer(current_node, answer);
    Tree_node_t *new_node = (pos_ans) ? current_node->left : current_node->right;

    (new_node) ? AkinatorQuest(tree, new_node) : AkinatorsVerdict(tree, current_node, answer, pos_ans);
}

bool PositiveAnswer(Tree_node_t *node, char *answer)
{
    GONDON(node)
    GONDON(answer)

    if (strcmp(answer, "да") == 0)
        return true;
    return false;
}

void AkinatorComparation(Forest *tree, Tree_node_t *current_node)
{
    GONDON(tree)
    GONDON(current_node)
    Stack_t stk1 = {};
    StackInit(&stk1, stk_size);
    Stack_t stk2 = {};
    StackInit(&stk2, stk_size);

    PersInfo first_pers = {};
    printf("Введите 1-гo персонажа:\n");
    PersInit(tree, &first_pers);
    TreeSearch(tree, tree->root, &stk1, &first_pers);

    PersInfo second_pers = {};
    printf("Введите 2-гo персонажа:\n");
    PersInit(tree, &second_pers);
    TreeSearch(tree, tree->root, &stk2, &second_pers);

    if (!first_pers.finded || !second_pers.finded) {
        printf("%sOшибкa в вводе персонажей%s\n", RED, RES);
        return;
    }
    PrintCompResults(&first_pers, &second_pers, &stk1, &stk2);
    PersDestroy(&first_pers);
    PersDestroy(&second_pers);
}

void PersInit(Forest *tree, PersInfo *pers)
{
    pers->answer = (char *) calloc(_word_len_, sizeof(char));
    GONDON(pers->answer);
    pers->hash = GetAns(&pers->answer);

    pers->path = (bool *) calloc(tree->depth, sizeof(bool));
    GONDON(pers->path)
    pers->index = 0;
    pers->finded = false;
}

void PersDestroy(PersInfo *pers)
{
    GONDON(pers)
    free(pers->answer);
    free(pers->path);
    memset(pers, 0, sizeof(PersInfo));
    pers = NULL;
}

void PrintCompResults(PersInfo *first_pers, PersInfo *second_pers, Stack_t *stk1, Stack_t *stk2)
{
    if (first_pers->path[first_pers->index] == second_pers->path[second_pers->index]) {
        printf("%sСХОДСТВА:%s\n", GREEN, RES);
        while (first_pers->path[first_pers->index] == second_pers->path[second_pers->index]) {
            if (!first_pers->path[first_pers->index]) printf("HE ");
            printf("%s\n", StackPop(stk1));
            StackPop(stk2);
            first_pers->index--; second_pers->index--;
        }
    }
    else
        printf("%sСХОДСТВ НЕТ%s\n", GREEN, RES);
    printf("%sРАЗЛИЧИЯ:%s\n", RED, RES);
    printf("%s%s:%s\n", ORANGE_MASLO, first_pers->answer, RES);
    PrintFeatures(stk1, first_pers);

    printf("%s%s:%s\n", ORANGE_MASLO, second_pers->answer, RES);
    PrintFeatures(stk2, second_pers);
}

void PrintFeatures(Stack_t *stk, PersInfo *pers)
{
    while (stk->size > 0) {
        if (!pers->path[pers->index--]) printf("HE ");
        printf("%s\n", StackPop(stk));
    }
}

void AkinatorsVerdict(Forest *tree, Tree_node_t *current_node, char *answer, bool pos_ans)
{
    GONDON(tree)
    GONDON(current_node)
    GONDON(answer)

    if (pos_ans) {
        printf("%sЯ победил, УXAXA%s\n", GREEN, RES);
        return;
    }
    printf("A кто это?\n");
    GetAns(&answer);

    char *second_answer = (char *) calloc(_word_len_, sizeof(char));
    GONDON(second_answer)

    printf("Чем %s отличается от %s?\n", answer, current_node->value);
    GetAns(&second_answer);
    if (current_node->parent->left == current_node)
        ConnectLeftBranch(tree, current_node, answer, second_answer);
    else
        ConnectRightBranch(tree, current_node, answer, second_answer);
    WritePreorder(tree);
    free(second_answer);
    printf("%sДобавлено)%s\n", GREEN, RES);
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

void ConnectRightBranch(Forest *tree, Tree_node_t *current_node, const char *answer, const char *second_answer)
{
    GONDON(tree)
    GONDON(answer)
    GONDON(second_answer)

    LinkRight(tree, current_node->parent, second_answer);
    LinkLeft(tree, current_node->parent->right, answer);
    LinkRight(tree, current_node->parent->right, current_node->value);
    DeleteTNT(tree, current_node);
}

void ConnectLeftBranch(Forest *tree, Tree_node_t *current_node, const char *answer, const char *second_answer)
{
    GONDON(tree)
    GONDON(answer)
    GONDON(second_answer)

    LinkLeft(tree, current_node->parent, second_answer);
    LinkLeft(tree, current_node->parent->left, answer);
    LinkRight(tree, current_node->parent->left, current_node->value);
    DeleteTNT(tree, current_node);
}