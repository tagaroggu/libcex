#include <stdio.h>
#include <assert.h>
#include <string.h>

#define LIBCEX_IMPLEMENTATION
#include "../src/libcex.h"

void justElement() {
    struct Node *element = createElement("element", NULL, NULL);

    int result = strcmp(NodeToString(element), "<element></element>");

    assert(result == 0);
    printf("justElement: %i\n", result);
}

void elementWithChild() {
    struct Node *element = createElement("parent", NULL,
        createElement("child", NULL, NULL)
    );

    int result = strcmp(NodeToString(element), "<parent><child></child></parent>");

    assert(result == 0);

    printf("elementWithChild: %i\n", result);
}

void elementsNested() {
    struct Node *parent = createElement("0", NULL, NULL);
    struct Node *cElement = parent;
    for (int i = 0; i < 10; i++) {
        char *tempName = malloc(sizeof(char) * 3);
        snprintf(tempName, 3, "%i", i + 1);

        struct Node *tempElement = createElement(tempName, NULL, NULL);
        free(tempName);

        appendChild(cElement, tempElement);
        cElement = tempElement;
    }

    int result = strcmp(NodeToString(parent), "<0><1><2><3><4><5><6><7><8><9><10></10></9></8></7></6></5></4></3></2></1></0>");

    assert(result == 0);

    printf("elementsNested: %i\n", result);
}

void justText() {
    char str[13] = "Hello, World";
    struct Node *text = createText(str);

    int result = strcmp(NodeToString(text), str);

    assert(result == 0);

    printf("justText: %i\n", result);
}

void elementWithText() {
    struct Node *element = createElement("element", NULL, createText("text"));

    int result = strcmp(NodeToString(element), "<element>text</element>");

    assert(result == 0);

    printf("elementWithText: %i\n", result);
}

struct Node *hMacroExample(struct Property *properties, struct Node *children) {
    return createElement("example", properties, children);
}

void hMacro() {
    struct Node *f = h(hMacroExample, NULL, NULL);
    struct Node *s = h("example", NULL, NULL);

    int result = strcmp(NodeToString(f), NodeToString(s));

    assert(result == 0);

    printf("hMacro: %i\n", result);
}

int main() {
    justElement();
    elementWithChild();
    elementsNested();
    justText();
    elementWithText();
    hMacro();

    return 0;
}