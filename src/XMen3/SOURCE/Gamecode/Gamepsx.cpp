// Gamepsx.cpp -- the trees of buttons that lead to a character's moves

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"
#include "header_inline.h"

int control_version = 1;
int joy_block;
int current_character;
button_node_tag *current_node_p;
button_node_tag *node_array_p;

/*
================
find_main_nodes

Prepares the loaded nodes of a character: turns the numbers in them into pointers and enters where each of its trees begins. An animation of -2, -3
and so on stands in front of tree 0, 1 and so on, -999 behind the last node. The first three trees have to be there. Returns tree 0
================
*/
button_node_tag *find_main_nodes(int type, button_node_tag *node_p)
{
    int t;

    memset(combo_store, 0, sizeof(combo_store));

    // child_p and sibling_p are numbers of nodes in the file
    while (node_p->animation != -999)
    {
        if (node_p->child_p)
        {
            node_p->child_p = &character_node_base_p[(int) node_p->child_p];
        }
        if (node_p->sibling_p)
        {
            node_p->sibling_p = &character_node_base_p[(int) node_p->sibling_p];
        }

        if (node_p->animation < -1)
        {
            t = -node_p->animation;
            t -= 2;

            if (Node_Types[type][t] == node_p + 1)
            {
                printf("Err warning ch %d node %d already defined\n", type, t);
            }
            else
            {
                Node_Types[type][t] = node_p + 1;
            }
        }

        node_p++;
    }

    PX_ASSERT(Node_Types[type][0]!=NULL, 147);
    PX_ASSERT(Node_Types[type][0]->animation > -2, 148);
    PX_ASSERT(Node_Types[type][1]!=NULL, 149);
    PX_ASSERT(Node_Types[type][1]->animation > -2, 150);
    PX_ASSERT(Node_Types[type][2]!=NULL, 151);
    PX_ASSERT(Node_Types[type][2]->animation > -2, 152);

    return Node_Types[type][0];
}

/*
================
clear_main_nodes
================
*/
void clear_main_nodes(int type)
{
    int i;

    for (i = 0; i < 7; i++)
    {
        Node_Types[type][i] = NULL;
    }
}
