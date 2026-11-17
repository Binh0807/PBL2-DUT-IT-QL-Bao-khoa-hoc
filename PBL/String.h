#ifndef STRING_H
#define STRING_H

#include <iostream>
using namespace std;

// Lop String: tu quan ly chuoi ky tu dong bang char*, chi dung <iostream>
class String
{
    private:
        char* data;
        int length;
        void copy(const char* s);
    public:
        String();
        String(const char* s);
        String(const String& other);
        ~String();

        String& operator=(const String& other);
        String& operator=(const char* s);

        int size() const;
        bool empty() const;
        const char* c_str() const;

        char operator[](int index) const;
        char& operator[](int index);

        int compare(const String& other) const;
        bool operator==(const String& other) const;
        bool operator!=(const String& other) const;
        bool operator<(const String& other) const;
        bool operator>(const String& other) const;

        String operator+(const String& other) const;
        String operator+(const char* s) const;

        String toLower() const;
        String toUpper() const;
        bool laToanSo() const;
        bool equalsIgnoreCase(const String& other) const;
        bool containsIgnoreCase(const String& key) const;
        bool hasChar(char c) const;
        String substr(int start, int count) const;
        // Cat bo khoang trang / tab / xuong dong o hai dau chuoi
        String trim() const;

        static String repeat(char c, int count);
        static String fromInt(int value);
        // Doc nguyen 1 dong (khong bo qua khoang trang dau). Tra ve false neu het du lieu.
        static bool getline(istream& in, String& s);

        friend istream& operator>>(istream& in, String& s);
        friend ostream& operator<<(ostream& out, const String& s);
};

#endif
