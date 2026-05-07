#include "Var.h"
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <iostream>

// CLEAR
void Var::clear() {

    if (type == VarType::CSTRING)
        delete[] sVal;
    type = VarType::EMPTY;
}

// COPY
void Var::copyFrom(const Var& other) {

    clear();
    type = other.type;
    if (other.type == VarType::INT)
        iVal = other.iVal;
    else if (other.type == VarType::DOUBLE)
        dVal = other.dVal;
    else if (other.type == VarType::CSTRING) {
        size_t len = strlen(other.sVal) + 1;
        sVal = new char[len];
        strcpy_s(sVal, len, other.sVal);
    }
}

// CONSTRUCTORS

// DEFAULT
Var::Var() : type(VarType::EMPTY) {}

// INT
Var:: Var(int v) : type(VarType::INT), iVal(v) {}

// DOUBLE
Var::Var(double v) : type(VarType::DOUBLE), dVal(v) {}

// STRING
Var::Var(const char* v) {

    if (v) {
        type = VarType::CSTRING;
        size_t len = strlen(v) + 1;
        sVal = new char[len];
        strcpy_s(sVal, len, v);
    }
    else {
        type = VarType::EMPTY;
    }
}

// DESTRUCTOR
Var::~Var() {
    clear();
}

// COPY CONSTRUCTOR
Var::Var(const Var& other) : type(VarType::EMPTY) { copyFrom(other); }

// OPERATOR =
Var& Var::operator=(const Var& other) {

    if (this == &other)
        return *this;
    copyFrom(other);
    return *this;
}

// OPERATOR =(int)
Var& Var::operator=(int v) {

    clear();
    type = VarType::INT;
    iVal = v;
    return *this;
}

// OPERATOR =(double)
Var& Var::operator=(double v) {

    clear();
    type = VarType::DOUBLE;
    dVal = v;
    return *this;
}

// OPERATOR =(const char*)
Var& Var::operator=(const char* v) {

    clear();
    if (!v) {
        return *this;
    }
    type = VarType::CSTRING;
    size_t len = strlen(v) + 1;
    sVal = new char[len];
    strcpy_s(sVal, len, v);
    return *this;
}

// TO INT
int Var::toInt() const {

    if (type == VarType::INT)
        return iVal;
    else if (type == VarType::DOUBLE)
        return (int)dVal;
    else if (type == VarType::CSTRING)
        return atoi(sVal);
    return 0;
}

// TO DOUBLE
double Var::toDouble() const {

    if (type == VarType::DOUBLE)
        return dVal;
    else if (type == VarType::INT)
        return (double)iVal;
    else if (type == VarType::CSTRING)
        return atof(sVal);
    return 0.0;
}

// TO CSTRING
char* Var::toCString() const {

    if (type == VarType::EMPTY) {
        char* empty = new char[1];
        empty[0] = '\0';
        return empty;
    }
    size_t len = (type == VarType::CSTRING) ? strlen(sVal) + 1 : 50;
    char* result = new char[len];

    if (type == VarType::CSTRING)
        strcpy_s(result, len, sVal);
    else if (type == VarType::INT)
        sprintf_s(result, len, "%d", iVal);
    else if (type == VarType::DOUBLE)
        sprintf_s(result, len, "%.3f", dVal);
    return result;
}

// OPERATOR +
Var Var::operator+(const Var& other) const {
    // EMPTY
    if (type == VarType::EMPTY || other.type == VarType::EMPTY) return Var();
    // INT
    if (type == VarType::INT) return Var(iVal + other.toInt());
    // DOUBLE
    else if (type == VarType::DOUBLE) return Var(dVal + other.toDouble());
    // CSTRING
    else if (type == VarType::CSTRING) {
        char* a = toCString();
        char* b = other.toCString();

        size_t lenA = strlen(a);
        size_t lenB = strlen(b);
        size_t len = lenA + lenB + 1;
        char* res = new char[len];

        strcpy_s(res, len, a);
        strcat_s(res, len, b);

        delete[] a;
        delete[] b;

        Var result(res);
        delete[] res;
        return result;
    }
}

// OPERATOR -
Var Var::operator-(const Var& other) const {
    // EMPTY
    if (type == VarType::EMPTY || other.type == VarType::EMPTY) return Var();
    // INT
    else if (type == VarType::INT) return Var(iVal - other.toInt());
    // DOUBLE
    else if (type == VarType::DOUBLE)
        return Var(dVal - other.toDouble());
    // CSTRING
    else if (type == VarType::CSTRING)
        return Var(atof(sVal) - other.toDouble());

}

// OPERATOR *
Var Var::operator*(const Var& other) const {
    // EMPTY
    if (type == VarType::EMPTY || other.type == VarType::EMPTY) return Var();
    // INT
    else if (type == VarType::INT) return Var(iVal * other.toInt());
    // DOUBLE
    else if (type == VarType::DOUBLE) return Var(dVal * other.toDouble());
    // CSTRING
    else if (type == VarType::CSTRING) {
        char* a = toCString();
        char* b = other.toCString();

        bool table[256] = { false };
        for (size_t i = 0; b[i] != '\0'; i++) {
            table[(unsigned char)b[i]] = true;
        }
        size_t len = 0;
        for (size_t i = 0; a[i] != '\0'; i++) {
            if (table[(unsigned char)a[i]])
                len++;
        }
        char* res = new char[len + 1];
        size_t k = 0;

        for (size_t i = 0; a[i] != '\0'; i++) {
            if (table[(unsigned char)a[i]])
                res[k++] = a[i];
        }
        res[k] = '\0';
        Var result(res);

        delete[] a;
        delete[] b;
        delete[] res;
        return result;
    }
}

// OPERATOR /
Var Var::operator/(const Var& other) const {
    // EMPTY
    if (type == VarType::EMPTY || other.type == VarType::EMPTY) return Var();
    // INT
    else if (type == VarType::INT) {
        int b = other.toInt();
        if (b == 0) return Var();
        return Var(iVal / b);
    }
    // DOUBLE
    else if (type == VarType::DOUBLE) {
        double b = other.toDouble();
        if (b == 0.0) return Var();
        return Var(dVal / b);
    }
    // CSTRING
    else if (type == VarType::CSTRING) {

        char* a = toCString();
        char* b = other.toCString();

        bool table[256] = { false };
        for (size_t i = 0; b[i] != '\0'; i++) {
            table[(unsigned char)b[i]] = true;
        }
        size_t len = 0;
        for (size_t i = 0; a[i] != '\0'; i++) {
            if (!table[(unsigned char)a[i]])
                len++;
        }
        char* res = new char[len + 1];
        size_t k = 0;
        for (size_t i = 0; a[i] != '\0'; i++) {
            if (!table[(unsigned char)a[i]])
                res[k++] = a[i];
        }
        res[k] = '\0';
        Var result(res);
        delete[] a;
        delete[] b;
        delete[] res;
        return result;
    }
}

// OPERATORS +=, -=, *=, /=
Var& Var::operator+=(const Var& other) {
    *this = *this + other;
    return *this;
}
Var& Var::operator-=(const Var& other) {
    *this = *this - other;
    return *this;
}
Var& Var::operator*=(const Var& other) {
    *this = *this * other;
    return *this;
}
Var& Var::operator/=(const Var& other) {
    *this = *this / other;
    return *this;
}

// OPERATOR ==
bool Var::operator==(const Var& other) const {
    // EMPTY
    if (type == VarType::EMPTY && other.type == VarType::EMPTY) return true;
    else if (type == VarType::EMPTY || other.type == VarType::EMPTY) return false;
    // INT
    else if (type == VarType::INT) return iVal == other.toInt();
    // DOUBLE
    else if (type == VarType::DOUBLE) return dVal == other.toDouble();
    // CSTRING
    else if (type == VarType::CSTRING) return strcmp(sVal, other.toCString()) == 0;
}

// OPERATOR !=
bool Var::operator!=(const Var& other) const {
    return !(*this == other);
}

//SHOW
void Var::show() const {
    if (type == VarType::EMPTY) { std::cout << "EMPTY"; }
    else if (type == VarType::INT) { std::cout << iVal; }
    else if (type == VarType::DOUBLE) { std::cout << dVal; }
    else if (type == VarType::CSTRING) { std::cout << sVal; }
}