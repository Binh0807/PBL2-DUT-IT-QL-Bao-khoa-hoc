#include <iostream>
using namespace std;

// Lop String: tu quan ly chuoi ky tu dong bang mang char*, chi dung <iostream>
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
        bool containsIgnoreCase(const String& key) const;
        String substr(int start, int count) const;

        static String repeat(char c, int count);
        static String fromInt(int value);
        static void getline(istream& in, String& s);

        friend istream& operator>>(istream& in, String& s);
        friend ostream& operator<<(ostream& out, const String& s);
};
