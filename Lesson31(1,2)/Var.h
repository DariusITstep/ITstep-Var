#pragma once

#include <cstring>
#include <cstdlib>
#include <cstdio>

enum class VarType {
    INT, DOUBLE, CSTRING, EMPTY
};

class Var {
private:

    VarType type;

    union {
        int iVal;
        double dVal;
        char* sVal;
    };

    // CLEAR
    void clear();

    // COPY
    void copyFrom(const Var& other);

public:

    // DEFAULT
    Var();

    // INT
    Var(int v);

    // DOUBLE
    Var(double v);

    // STRING
    Var(const char* v);

    // DESTRUCTOR
    ~Var();

    // COPY CONSTRUCTOR
    Var(const Var& other);

    // OPERATOR =
    Var& operator=(const Var& other);

    // OPERATOR =(int)
    Var& operator=(int v);

    // OPERATOR =(double)
    Var& operator=(double v);

    // OPERATOR =(const char*)
    Var& operator=(const char* v);

    // TO INT
    int toInt() const;

    // TO DOUBLE
    double toDouble() const;

    // TO CSTRING
    char* toCString() const;

    // OPERATOR +
    Var operator+(const Var& other) const;

    // OPERATOR -
    Var operator-(const Var& other) const;

    // OPERATOR *
    Var operator*(const Var& other) const;

    // OPERATOR /
    Var operator/(const Var& other) const;

    // OPERATORS +=, -=, *=, /=
    Var& operator+=(const Var& other);
    Var& operator-=(const Var& other);
    Var& operator*=(const Var& other);
    Var& operator/=(const Var& other);

    // OPERATOR ==
    bool operator==(const Var& other) const;

    // OPERATOR !=
    bool operator!=(const Var& other) const;

    //SHOW
    void show() const;
};