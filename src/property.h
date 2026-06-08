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