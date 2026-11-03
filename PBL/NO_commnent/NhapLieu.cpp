#include "String.h"
#include "LoiNgoaiLe.h"
#include "NhapLieu.h"

int NhapLieu::docSo(const String& loiNhac, int nhoNhat, int lonNhat)
{
    cout << loiNhac;
    int v = 0;
    if (!(cin >> v)) {
        bool het = cin.eof();
        cin.clear();
        if (het) throw LoiNgoaiLe("Het du lieu nhap");
        cin.ignore(10000, '\n');
        throw LoiNgoaiLe("Gia tri nhap khong phai la so nguyen");
    }
    cin.ignore(10000, '\n');
    if (v < nhoNhat || v > lonNhat) {
        throw LoiNgoaiLe(String("Gia tri phai nam trong khoang [") + String::fromInt(nhoNhat) +
                         ", " + String::fromInt(lonNhat) + "]");
    }
    return v;
}

String NhapLieu::docDong(const String& loiNhac, bool choPhepRong)
{
    cout << loiNhac;
    String s;
    if (!String::getline(cin, s)) throw LoiNgoaiLe("Het du lieu nhap");
    if (!choPhepRong && s.empty()) throw LoiNgoaiLe("Khong duoc de trong");
    return s;
}
