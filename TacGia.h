// Lop TacGia: thong tin ve tac gia cua bai bao
class TacGia
{
    private:
        String TacGiaTen;
    public:
        TacGia();
        TacGia(String tacGia);
        virtual ~TacGia() {}

        String getTacGia() const;
        void setTacGia(String tacGia);

        void Nhapthongtin();
        void Xuatthongtin() const;
        void Suathongtin();
};
