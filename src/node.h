#ifndef LIBCEX_NODE_H
#define LIBCEX_NODE_H

#include "property.h"

enum NodeType {
    NODE_ELEMENT,
    NODE_TEXT,
    NODE_COMMENT
};

struct Node {
    enum NodeType type;
    void *data;
    struct Node *nextSibling;
};

struct Element {
    char *name;
    struct Property *properties;
    struct Node *children;
};

typedef struct Node* (*FunctionElement)(struct Property *properties, struct Node *children);

struct Text {
    char *text;
};

struct Comment {
    char *text;
};

// NODE
void appendSibling(struct Node *first, struct Node *second);
char *NodeToString(struct Node *node);
void freeNode(struct Node *node);

// ELEMENT
int appendChild(struct Node *parent, struct Node *child);
struct Node *createElement(char *name, struct Property *properties, struct Node *children);
struct Node *createElementFromFunction(FunctionElement function, struct Property *properties, struct Node *children);
#define h(creator, properties, children) _Generic((creator), char*: createElement, FunctionElement: createElementFromFunction)(creator, properties, children);
char *ElementToString(struct Element *element);
void *freeElement(struct Element *element);

// TEXT
struct Node *createText(char *text);
char *TextToString(struct Text *text);
void freeText(struct Text *text);

// COMMENT
struct Node *createComment(char *text);
char *CommentToString(struct Comment *comment);
void freeComment(struct Comment *comment);

#endif
#ifdef LIBCEX_NODE_IMPLEMENTATION

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// NODE

void appendSibling(struct Node *first, struct Node *second) {
    struct Node *cNode = first;

    while (cNode->nextSibling != NULL) {
        cNode = cNode->nextSibling;
    }

    cNode->nextSibling = second;
}

char *NodeToString(struct Node *node) {
    if (node == NULL) {
        return NULL;
    }

    switch (node->type) {
        case NODE_ELEMENT:
            return ElementToString((struct Element*)node->data);
            break;
        case NODE_TEXT:
            return TextToString((struct Text*)node->data);
            break;
        case NODE_COMMENT:
            return CommentToString((struct Comment*)node->data);
            break;
        default:
            return NULL;
    }
}

char *NodeSiblingsToString(struct Node *node) {
    if (node == NULL) {
        return NULL;
    }

    char *cStr = NodeToString(node);

    if (node->nextSibling != NULL) {
        char *prevStr = NodeSiblingsToString(node->nextSibling);

        if (prevStr != NULL) {
            size_t prevStrLen = strlen(prevStr);

            size_t cStrLen = strlen(cStr);

            size_t outputLen = cStrLen + prevStrLen + 1;

            char *output = malloc(sizeof(char) * (cStrLen + prevStrLen + 1));

            snprintf(output, outputLen, "%s%s", cStr, prevStr);

            free(cStr);
            free(prevStr);

            return output;
        } else {
            return cStr;
        }
    } else {
        return cStr;
    }
}

void freeNode(struct Node *node) {
    switch (node->type) {
        case NODE_ELEMENT:
            freeElement((struct Element*)node->data);
            break;
        case NODE_TEXT:
            freeText((struct Text*)node->data);
            break;
        case NODE_COMMENT:
            freeComment((struct Comment*)node->data);
            break;
    }

    if (node->nextSibling != NULL) {
        freeNode(node->nextSibling);
    }

    free(node);
}

// ELEMENT

int appendChild(struct Node *parent, struct Node *child) {
    if (parent->type == NODE_ELEMENT) {
        if (((struct Element*)parent->data)->children != NULL) {
            struct Node *cNode = ((struct Element*)parent->data)->children;

            appendSibling(cNode, child);
        } else {
            ((struct Element*)parent->data)->children = child;
        }

        return 0;
    } else {
        return -1;
    }
}

struct Node *createElement(char *name, struct Property *properties, struct Node *children) {
    struct Node *output = (struct Node*)malloc(sizeof(struct Node));
    output->type = NODE_ELEMENT;

    output->data = malloc(sizeof(struct Element));

    size_t nameLen = strlen(name);
    ((struct Element*)output->data)->name = malloc(sizeof(char) * (nameLen + 1));
    strncpy(((struct Element*)output->data)->name, name, nameLen);

    ((struct Element*)output->data)->properties = properties;

    ((struct Element*)output->data)->children = children;

    output->nextSibling = NULL;

    return output;
}

struct Node *createElementFromFunction(FunctionElement function, struct Property *properties, struct Node *children) {
    return function(properties, children);
}

char *ElementChildrenToString(struct Element *element) {
    return NodeSiblingsToString(element->children);
}

char *ElementToString(struct Element *element) {
    if (element == NULL) return NULL;
    size_t nameLen = strlen(element->name);

    char *properties = PropertiesToString(element->properties);
    if (properties == NULL) {
        properties = malloc(sizeof(char) * 1);
        strncpy(properties, "", 1);
    } else {
        size_t tempLen = strlen(properties) + 2;
        char *temp = malloc(sizeof(char) * tempLen);

        snprintf(temp, tempLen, " %s", properties);
        free(properties);

        properties = temp;
    }
    size_t propLen = strlen(properties);

    char *children = ElementChildrenToString(element);
    if (children == NULL) {
        children = malloc(sizeof(char) * 1);
        strncpy(children, "", 1);
    }
    size_t childrenLen = strlen(children);

    // <$name$properties>$children</$name> = nameLen * 2 + propLen + childrenLen + 5 + 1

    size_t outputLen = nameLen * 2 + propLen + childrenLen + 6;
    char *output = malloc(sizeof(char) * outputLen);

    snprintf(output, outputLen, "<%s%s>%s</%s>", element->name, properties, children, element->name);

    free(properties);
    free(children);

    return output;
}

void *freeElement(struct Element *element) {
    free(element->name);
    freeProperties(element->properties);
    
    freeNode(element->children);

    free(element);
}

// TEXT

struct Node *createText(char *text) {
    struct Node *output = (struct Node*)malloc(sizeof(struct Node));
    output->type = NODE_TEXT;

    output->data = malloc(sizeof(struct Text));

    size_t textLen = strlen(text);
    ((struct Text*)output->data)->text = (char*)malloc(sizeof(char) * (textLen + 1));
    strncpy(((struct Text*)output->data)->text, text, textLen);

    output->nextSibling = NULL;

    return output;
}

char *TextToString(struct Text *text) {
    if (text == NULL) {
        return NULL;
    }

    size_t textLen = strlen(text->text);
    char *output = malloc(sizeof(char) * (textLen + 1));
    strncpy(output, text->text, textLen);

    return output;
}

void freeText(struct Text *text) {
    free(text->text);
    free(text);
}

// COMMENT

struct Node *createComment(char *text) {
    struct Node *output = (struct Node*)malloc(sizeof(struct Node));
    output->type = NODE_COMMENT;

    output->data = malloc(sizeof(struct Comment));

    size_t textLen = strlen(text);
    ((struct Comment*)output->data)->text = malloc(sizeof(char) * (textLen + 1));
    strncpy(((struct Comment*)output->data)->text, text, textLen);

    output->nextSibling = NULL;

    return output;
}

char *CommentToString(struct Comment *comment) {
    if (comment == NULL) {
        return NULL;
    }

    size_t textLen = strlen(comment->text);
    // "<!--" and "-->\0" is 8 bytes
    char *output = malloc(sizeof(char) * (textLen + 8));
    snprintf(output, textLen + 8, "<!--%s-->", comment->text);

    return output;
}

void freeComment(struct Comment *comment) {
    free(comment->text);
    free(comment);
}

#endif