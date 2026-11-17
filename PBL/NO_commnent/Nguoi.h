#include"String.h"
#include"ThucThe.h"
class Nguoi : public ThucThe
{
    protected:
       String ma;
       String Ten;
       String LienHe;
    public:
       Nguoi();
       Nguoi(String ma, String ten, String lienHe);
       virtual ~Nguoi() {}


       String getMa() const;
       String getTen() const;
       String getLienHe() const;
       
       void setMa(String ma);
       void setTen(String ten);
       void setLienHe(String  lienHe);

       String getID() const override;
       virtual void Nhapthongtin() override;
       virtual void Xuatthongtin() const override;
       virtual void Suathongtin()  override;
       virtual String toDong() const override;

};