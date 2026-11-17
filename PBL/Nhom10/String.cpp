#include "String.h"

void String::copy(const char* s)
{
    if (!s) s = "";
    length = 0;
    while (s[length] != '\0') length++;
    data = new char[static_cast<size_t>(length + 1)];
    for (int i = 0; i < length; i++) data[i] = s[i];
    data[length] = '\0';
}

String::String() : data(nullptr), length(0)
{
    copy("");
}

String::String(const char* s) : data(nullptr), length(0)
{
    copy(s);
}

String::String(const String& other) : data(nullptr), length(0)
{
    copy(other.data);
}

String::~String()
{
    delete[] data;
}

String& String::operator=(const String& other)
{
    if (this != &other) {
        char* old = data;
        copy(other.data);
        delete[] old;
    }
    return *this;
}

String& String::operator=(const char* s)
{
    char* old = data;
    copy(s);
    delete[] old;
    return *this;
}

int String::size() const { return length; }
bool String::empty() const { return length == 0; }
const char* String::c_str() const { return data; }

char String::operator[](int index) const { return data[index]; }
char& String::operator[](int index) { return data[index]; }

int String::compare(const String& other) const
{
    int i = 0;
    while (data[i] != '\0' && other.data[i] != '\0' && data[i] == other.data[i]) i++;
    return static_cast<unsigned char>(data[i]) - static_cast<unsigned char>(other.data[i]);
}

bool String::operator==(const String& other) const { return compare(other) == 0; }
bool String::operator!=(const String& other) const { return compare(other) != 0; }
bool String::operator<(const String& other) const { return compare(other) < 0; }
bool String::operator>(const String& other) const { return compare(other) > 0; }

String String::operator+(const String& other) const
{
    int newLen = length + other.length;
    char* buf = new char[static_cast<size_t>(newLen + 1)];
    for (int i = 0; i < length; i++) buf[i] = data[i];
    for (int j = 0; j < other.length; j++) buf[length + j] = other.data[j];
    buf[newLen] = '\0';
    String res(buf);
    delete[] buf;
    return res;
}

String String::operator+(const char* s) const
{
    return *this + String(s);
}

String String::toLower() const
{
    String res(*this);
    for (int i = 0; i < res.length; i++) {
        if (res.data[i] >= 'A' && res.data[i] <= 'Z') {
            res.data[i] = static_cast<char>(res.data[i] - 'A' + 'a');
        }
    }
    return res;
}

String String::toUpper() const
{
    String res(*this);
    for (int i = 0; i < res.length; i++) {
        if (res.data[i] >= 'a' && res.data[i] <= 'z') {
            res.data[i] = static_cast<char>(res.data[i] - 'a' + 'A');
        }
    }
    return res;
}

bool String::laToanSo() const
{
    if (length == 0) return false;
    for (int i = 0; i < length; i++) {
        if (data[i] < '0' || data[i] > '9') return false;
    }
    return true;
}

bool String::equalsIgnoreCase(const String& other) const
{
    return toLower() == other.toLower();
}

bool String::containsIgnoreCase(const String& key) const
{
    if (key.length == 0) return true;
    if (key.length > length) return false;
    String sLow = this->toLower();
    String kLow = key.toLower();
    for (int i = 0; i <= sLow.length - kLow.length; i++) {
        int j = 0;
        while (j < kLow.length && sLow.data[i + j] == kLow.data[j]) j++;
        if (j == kLow.length) return true;
    }
    return false;
}

bool String::hasChar(char c) const
{
    for (int i = 0; i < length; i++) {
        if (data[i] == c) return true;
    }
    return false;
}

String String::substr(int start, int count) const
{
    if (start < 0) start = 0;
    if (start >= length || count <= 0) return String("");
    if (start + count > length) count = length - start;
    char* buf = new char[static_cast<size_t>(count + 1)];
    for (int i = 0; i < count; i++) buf[i] = data[start + i];
    buf[count] = '\0';
    String res(buf);
    delete[] buf;
    return res;
}

String String::repeat(char c, int count)
{
    if (count <= 0) return String("");
    char* buf = new char[static_cast<size_t>(count + 1)];
    for (int i = 0; i < count; i++) buf[i] = c;
    buf[count] = '\0';
    String res(buf);
    delete[] buf;
    return res;
}

String String::fromInt(int value)
{
    char buf[32];
    int i = 0;
    bool neg = false;
    long long v = value;
    if (v < 0) {
        neg = true;
        v = -v;
    }
    do {
        buf[i++] = static_cast<char>('0' + (v % 10));
        v /= 10;
    } while (v > 0);
    if (neg) buf[i++] = '-';
    buf[i] = '\0';
    for (int j = 0; j < i / 2; j++) {
        char tmp = buf[j];
        buf[j] = buf[i - j - 1];
        buf[i - j - 1] = tmp;
    }
    return String(buf);
}

bool String::getline(istream& in, String& s)
{
    int cap = 64;
    int len = 0;
    char* buf = new char[static_cast<size_t>(cap)];
    char c = '\0';
    bool docDuoc = false;
    while (in.get(c)) {
        docDuoc = true;
        if (c == '\n') break;
        if (c == '\r') continue;
        if (len + 1 >= cap) {
            cap *= 2;
            char* newBuf = new char[static_cast<size_t>(cap)];
            for (int i = 0; i < len; i++) newBuf[i] = buf[i];
            delete[] buf;
            buf = newBuf;
        }
        buf[len++] = c;
    }
    buf[len] = '\0';
    s = buf;
    delete[] buf;
    return docDuoc;
}

istream& operator>>(istream& in, String& s)
{
    String::getline(in, s);
    return in;
}

ostream& operator<<(ostream& out, const String& s)
{
    out << s.data;
    return out;
}

String String::trim() const
{
    int a = 0;
    int b = length;
    while (a < b && (data[a] == ' ' || data[a] == '\t' || data[a] == '\r' || data[a] == '\n')) a++;
    while (b > a && (data[b - 1] == ' ' || data[b - 1] == '\t' || data[b - 1] == '\r' || data[b - 1] == '\n')) b--;
    return substr(a, b - a);
}
