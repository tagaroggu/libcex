//#include <string.h>
//#include <stdio.h>
//#include <stdlib.h>

#ifndef LIBCEX_PROPERTY_H
#define LIBCEX_PROPERTY_H
struct Property;

void appendProperty(struct Property *first, struct Property *second);

struct Property *createProperty(char *name, char *value);

void freeProperty(struct Property *property);

void freeProperties(struct Property *property);

char *PropertyToString(struct Property *property);

char *PropertiesToString(struct Property *property);

#endif
#ifdef LIBCEX_PROPERTY_IMPLEMENTATION

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

struct Property {
  char *name;
  char *value;
  struct Property *next;
};

void appendProperty(struct Property *first, struct Property *second) {
  first->next = second;
}

struct Property *createProperty(char *name, char *value) {
  struct Property *output = (struct Property*)malloc(sizeof(struct Property));

  output->name = malloc(sizeof(char) * strlen(name));
  strcpy(output->name, name);
  output->value = malloc(sizeof(char) * strlen(value));
  strcpy(output->value, value);
  output->next = NULL;
  return output;
}

void freeProperty(struct Property *property) {
  free(property->name);
  free(property->value);
  free(property);
}

void freeProperties(struct Property *property) {
  if (property->next != NULL) {
    freeProperties(property->next);
  }
  freeProperty(property);
}

char *PropertyToString(struct Property *property) {
  if (property == NULL) {
    return NULL;
  }
  // + 4 for = "" and \0
  size_t size = sizeof(char) * (strlen(property->name) + strlen(property->value) + 4);
  char *output = malloc(size);

  snprintf(output, size, "%s=\"%s\"", property->name, property->value);

  return output;
}

char *PropertiesToString(struct Property *property) {
  if (property == NULL) {
    return NULL;
  }
  char *currentStr = PropertyToString(property);

  if (property->next != NULL) {
    char *prevStr = PropertiesToString(property->next);
    
    size_t nextLen = sizeof(char) * (strlen(currentStr) + strlen(prevStr) + 2);
    char *nextStr = malloc(nextLen);
    
    snprintf(nextStr, nextLen, "%s %s", currentStr, prevStr);

    free(currentStr);
    free(prevStr);

    return nextStr;

  } else {
    return currentStr;
  }
}

#endif