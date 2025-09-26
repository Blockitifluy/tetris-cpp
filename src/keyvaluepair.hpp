#ifndef KEYVALUEPAIR_H
#define KEYVALUEPAIR_H

#include <cstdlib>
struct keyvaluepair
{
public:
    char *Key;
    char *Value;

    keyvaluepair(char *key, char *value)
    {
        Key = key;
        Value = value;
    }

    ~keyvaluepair()
    {
        free(Key);
        free(Value);
    }
};

#endif