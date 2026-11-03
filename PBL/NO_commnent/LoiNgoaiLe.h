class LoiNgoaiLe
{
    private:
        String thongBao;
        bool huy;
    public:
        LoiNgoaiLe(const String& thongBao, bool laHuy = false);
        String what() const;
        bool laHuy() const;
        static LoiNgoaiLe taoHuy();
};
