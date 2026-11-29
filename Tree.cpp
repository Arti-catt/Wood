#include "Tree.h"

typedef char *elem_t;

FILE *dump_file = fopen(DUMP_FILE, "wa");



void TreeInit(Forest *tree, const char *value)
{
    GONDON(tree)

    tree->root = NewTNT();
    tree->root->value = strdup(value);

    CommandsCreator(tree);
}

Tree_node_t *NewTNT()
{
    Tree_node_t *node = (Tree_node_t *) calloc(1, sizeof(Tree_node_t));
    GONDON(node)

    return node;
}

void LinkLeft(Forest *tree, Tree_node_t *parent, const char *value)
{
    GONDON(tree)
    GONDON(parent)
    GONDON(value)

    Link(parent, value, LEFT);
}

void LinkRight(Forest *tree, Tree_node_t *parent, const char *value)
{
    GONDON(tree)
    GONDON(parent)
    GONDON(value)

    Link(parent, value, RIGHT);
}

void Link(Tree_node_t *parent, const char *value, int mode)
{
    GONDON(parent)
    GONDON(value)

    Tree_node_t *node = NewTNT();

    switch(mode) {
        case LEFT:
            parent->left = node;
            break;
        case RIGHT:
            parent->right = node;
            break;
        default:
            GONDON(false)
    }

    node->value = strdup(value);
    node->parent = parent;
    node->root_dist = parent->root_dist + 1;
}

void DeleteTNT(Forest *tree, Tree_node_t *node)
{
    GONDON(node)

    if (node->left)
        DeleteTNT(tree, node->left);

    if (node->right)
        DeleteTNT(tree, node->right);

    memset(node, 0, sizeof(Tree_node_t));
    free(node);
    // if (tree->root) Dump(tree, tree->root, AFTER LOCAL_ARGS);
}

void TreePrint(Forest *tree, const Tree_node_t *node, FILE *file_out)
{
    GONDON(tree)
    GONDON(node)

    TreeRecPrint(tree, node, file_out);
    fprintf(file_out, "\n");
}

void TreeRecPrint(Forest *tree, const Tree_node_t *node, FILE *file_out)
{
    GONDON(tree)
    GONDON(node)

    fprintf(file_out, "(\"%s\"", node->value);
    if (node->left)
        TreeRecPrint(tree, node->left, file_out);
    else
        fprintf(file_out, " # ");

    if (node->right)
        TreeRecPrint(tree, node->right, file_out);
    else
        fprintf(file_out, " # ");

    fprintf(file_out, ")");
}

void TreeDestroy(Forest *tree)
{
    GONDON(tree)
    // Dump(tree, tree->root, BASE LOCAL_ARGS);
    DeleteTNT(tree, tree->root);

    memset(tree, 0, sizeof(Forest));
    tree = NULL;
    fclose(dump_file);
}

Tree_node_t *Chitalochka_Str(Forest *tree, Tree_node_t *parent, FILE *read_file)
{
    GONDON(tree) GONDON(read_file)
    
    static char collocation[_word_len_] = "";
    char symbol = fgetc(read_file);

    if (symbol == '(') {
        Tree_node_t *node = NewTNT();
        node->parent = parent;

        (parent == NULL) ? : node->root_dist = parent->root_dist + 1;

        fscanf(read_file, "\"%[^\"]\"", collocation);
        node->value = strdup(collocation);
        // printf("%p\n", node->value);
        node->left  = Chitalochka_Str(tree, node, read_file);
        node->right = Chitalochka_Str(tree, node, read_file);
        SkipSymbols(read_file);

        return node;
    }
    
    SkipSymbols(read_file);
    return NULL;
}

void SkipSymbols(FILE *read_file)
{
    GONDON(read_file)

    int symbol = 0;
    symbol = fgetc(read_file);

    while (symbol != ' ' && symbol != ')' && symbol != EOF)
        symbol = fgetc(read_file);
}

////////////////////////////////////////////////////////////////////////////

void Dump(Forest *tree, Tree_node_t *node, int mode LOCAL_PARS)     // Work with HTML file
{
    GONDON(tree)
    GONDON(node)

    AddBackgroundPicture(dump_file);
    fprintf(dump_file,
        "<h1>Dumping_Tree<img src=\"https://magnotek.ru/wp-content/uploads/2018/07/g0R5.gif\" width=\"20\"></h1>\n"
        "<p>"
        "<pre style=\"font-size: 24px;\">"
        "<span style=\"color: gold;\">File: %s, line: %d\n"
        "Function: <span style=\"font-weight: bold;\">%s</span>",
        file, line, function
    );
    DumpState(mode);
    DumpPicture(tree, node);
    // ErrorShredder(node);
    fprintf(dump_file,
        "\n"
        "<span style=\"font-weight: bold;\">__GRAPHIC_DUMP__</span>\n"
        "</pre>"
        "</p>\n"
        "<div style=\"text-align: center;\"><img src=\"/home/solo/Documents/GitHub/Wood/%s/%s\"></div>\n\n",
        FOLDER_NAME, tree->picture_name
    );
}

void DumpState(int mode)
{
    switch(mode) {
        case BEFORE:
            fprintf(dump_file, "(BEFORE)");
            break;
        case AFTER:
            fprintf(dump_file, "(AFTER)");
            break;
        default:
            break;
    }
    fprintf(dump_file, "</span>\n");
}

void DumpPicture(Forest *tree, Tree_node_t *node)     // Work with DOT file
{
    GONDON(node)

    static int open_check = mkdir(FOLDER_NAME, 0777);

    FILE *graph_file = fopen(DOT_FILE_NAME, "w");
    GONDON(graph_file)
    // Write in the html file
    WriteGeneralPart(graph_file);

    size_t index = 0;
    NodesCreator(tree, node, graph_file, &index);
    fprintf(graph_file, "}");

    fclose(graph_file);

    CommandsPreparation(tree);

    system(tree->command);
}

void WriteGeneralPart(FILE *graph_file)
{
    GONDON(graph_file)

    fprintf(graph_file,
        "digraph G {\n"
        // "\tnodesep = \"0.25\";\n"
        "\tbgcolor = \"transparent\";\n"  // transparent
        "\tnode [shape = Mrecord, color = darkred, style = filled, fillcolor = darkorange];\n"
        "\tedge [penwidth = 2];\n"
    );
    fprintf(graph_file, "\n");
}

void NodesCreator(Forest *tree, Tree_node_t *node, FILE *graph_file, size_t *index)
{
    GONDON(tree)
    GONDON(node)
    GONDON(graph_file)
    GONDON(index)

    // if (*index == 0) {
    //     fprintf(graph_file, "\tnode_%p [label = \"{{%s} | {%p} | {left | %p} | {right | %p} | {parent | %p} | {root_dist | %zd}}\"];\n",
    //             node, node->value, node, node->left, node->right, node->parent, node->root_dist);
    //     fprintf(graph_file, "\t{rank = %zd; node_%p;}\n\n", node->root_dist, node);
    // }
    if (*index == 0) {
        fprintf(graph_file, "\tnode_%p [label = \"{{%s} | {%s | %s}}\"];\n",
                node, node->value, (node->left) ? "yes" : "(nil)", (node->right) ? "no" : "(nil)");
        fprintf(graph_file, "\t{rank = %zd; node_%p;}\n\n", node->root_dist, node);
    }
    if (node->left) {
        CreateLeftNode(tree, node, graph_file, index);
        NodesCreator(tree, node->left, graph_file, index);
    }
    if (node->right) {
        CreateRightNode(tree, node, graph_file, index);
        NodesCreator(tree, node->right, graph_file, index);
    }
    return;
}

void CreateLeftNode(Forest *tree, Tree_node_t *node, FILE *graph_file, size_t *index)
{
    GONDON(tree)
    GONDON(node)
    GONDON(graph_file)
    GONDON(index)

    fprintf(graph_file,
        "\tnode_%p [label = \"{{%s} | {%s | %s}}\"];\n"
        "\t{rank = %zd; node_%p;}\n"
        "\tnode_%p -> node_%p [color = green];\n\n",
        node->left, node->left->value, (node->left->left) ? "yes" : "(nil)", (node->left->right) ? "no" : "(nil)",
        node->left->root_dist, node->left, node, node->left
    );

    ++(*index);
    fprintf(graph_file,
        "\tn_%zu [style = invis];\n"
        "\t{rank = %zd; n_%zu;}\n"
        "\tnode_%p -> n_%zu ;\n\n",
        *index, node->left->root_dist, *index, node, *index);
}

void CreateRightNode(Forest *tree, Tree_node_t *node, FILE *graph_file, size_t *index)
{
    GONDON(tree)
    GONDON(node)
    GONDON(graph_file)
    GONDON(index)

    if (node->left == NULL) {
        ++(*index);
        fprintf(graph_file,
            "\tn_%zu [style = invis];\n"
            "\t{rank = %zd; n_%zu;}\n"
            "\tnode_%p -> n_%zu ;\n\n",
            *index, node->right->root_dist, *index, node, *index);
    }

    fprintf(graph_file,
        "\tnode_%p [label = \"{{%s} | {%s | %s}}\"];\n"
        "\t{rank = %zd; node_%p;}\n"
        "\tnode_%p -> node_%p [color = red];\n\n",
        node->right, node->right->value, (node->right->left) ? "yes" : "(nil)", (node->right->right) ? "no" : "(nil)",
        node->right->root_dist, node->right, node, node->right
    );
}

void CommandsCreator(Forest *tree)
{
    GONDON(tree)

    strncpy(tree->command, "/usr/bin/dot -Tpng ", strlen("/usr/bin/dot -Tpng ") + 1);
    strncat(tree->command, DOT_FILE_NAME, strlen(DOT_FILE_NAME) + 1);
    strncat(tree->command, " -o ", 5);
    strncat(tree->command, FOLDER_NAME, strlen(FOLDER_NAME) + 1);
    strncat(tree->command, "/", 2);
}

void CommandsPreparation(Forest *tree)
{
    GONDON(tree)

    ClearNameEnd(tree->command, '/');
    snprintf(tree->picture_name, _len_command_, "graph%zu.png", tree->count_pict);
    strncat(tree->command, tree->picture_name, strlen(tree->picture_name));

    tree->count_pict++;
}

void ClearNameEnd(char *graph_name, int symbol)
{
    if (graph_name == NULL)
        return;
    char *letter = strrchr(graph_name, symbol);
    letter++;

    while (*letter != '\0')
        *(letter++) = 0;
}

void AddBackgroundPicture(FILE *file_html)
{
    GONDON(file_html)
    
    static int non_first = false;
    if (non_first)
        return;

    fprintf(file_html,
        "<body style =\"background-color: black; color: white;\">\n"
        // "background-image: url(\'/home/solo/Documents/GitHub/Doubly-Linked-List/kaneki_bubble_small.jpg\'); "
        // "background-size: cover; "
        // "background-repeat: no-repeat;"
        // "background-position: center; "
        // "background-attachment: fixed; "
        // "color: white;\">\n"
    );
    non_first = true;
}
