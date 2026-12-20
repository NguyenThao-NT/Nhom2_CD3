#include <iostream>
#include <string>
using namespace std;

// Gioi han so luong khach hang va hoa don
const int MAX_KH = 100;
const int MAX_HD = 500;


// ==================================================
// PHAN 1: CAC LOP KHACH HANG
// ==================================================

// Lop KhachHang la lop cha truu tuong
class KhachHang {
protected:
    string maKH;
    string hoTen;
    string diaChi;

public:
    // Ham khoi tao khach hang
    KhachHang(string ma, string ten, string dc) {
        maKH = ma;
        hoTen = ten;
        diaChi = dc;
    }

    // Ham huy ao de huy dung doi tuong lop con
    virtual ~KhachHang() {}

    // Cac ham lay thong tin khach hang
    string getMaKH() {
        return maKH;
    }

    string getHoTen() {
        return hoTen;
    }

    string getDiaChi() {
        return diaChi;
    }

    // Ham thuan ao: cac lop con phai tu dinh nghia
    virtual string getLoaiKH() = 0;

    virtual double phiMoiTruong(double tienNuoc) = 0;

    virtual double uuDai(double phiMTBac1) = 0;

    // Ham hien thi thong tin khach hang
    virtual void hienThi() {
        cout << "Ma khach hang: " << maKH << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "Dia chi: " << diaChi << endl;
        cout << "Loai khach hang: " << getLoaiKH() << endl;
    }
};


// Lop khach hang sinh hoat ke thua KhachHang
class KhachHangSinhHoat : public KhachHang {
public:
    KhachHangSinhHoat(string ma, string ten, string dc)
        : KhachHang(ma, ten, dc) {}

    string getLoaiKH() {
        return "Sinh hoat";
    }

    // Phi moi truong bang 5% tien nuoc
    double phiMoiTruong(double tienNuoc) {
        return tienNuoc * 0.05;
    }

    // Khach hang sinh hoat thong thuong khong duoc uu dai
    double uuDai(double phiMTBac1) {
        return 0;
    }
};


// Ho ngheo ke thua KhachHangSinhHoat
class HoNgheoNuoc : public KhachHangSinhHoat {
public:
    HoNgheoNuoc(string ma, string ten, string dc)
        : KhachHangSinhHoat(ma, ten, dc) {}

    string getLoaiKH() {
        return "Ho ngheo";
    }

    // Ho ngheo duoc mien phi moi truong o bac 1
    double uuDai(double phiMTBac1) {
        return phiMTBac1;
    }
};


// Lop ho kinh doanh ke thua KhachHang
class HoKinhDoanh : public KhachHang {
public:
    HoKinhDoanh(string ma, string ten, string dc)
        : KhachHang(ma, ten, dc) {}

    string getLoaiKH() {
        return "Kinh doanh";
    }

    double phiMoiTruong(double tienNuoc) {
        return tienNuoc * 0.05;
    }

    double uuDai(double phiMTBac1) {
        return 0;
    }
};


// Lop ho san xuat ke thua KhachHang
class HoSanXuat : public KhachHang {
public:
    HoSanXuat(string ma, string ten, string dc)
        : KhachHang(ma, ten, dc) {}

    string getLoaiKH() {
        return "San xuat";
    }

    double phiMoiTruong(double tienNuoc) {
        return tienNuoc * 0.05;
    }

    double uuDai(double phiMTBac1) {
        return 0;
    }
};


// ==================================================
// PHAN 2: CAC LOP BIEU GIA
// ==================================================

// Lop BieuGia la lop cha truu tuong
class BieuGia {
public:
    virtual ~BieuGia() {}

    // Ham tinh tien nuoc theo so m3 tieu thu
    virtual double tinhTien(int m3) = 0;

    // Ham lay ten bieu gia
    virtual string tenBieuGia() = 0;
};


// Bieu gia bac thang
class BacThang : public BieuGia {
public:
    double tinhTien(int m3) {
        if (m3 <= 10) {
            return m3 * 6000;
        }

        if (m3 <= 20) {
            return 10 * 6000 + (m3 - 10) * 7500;
        }

        return 10 * 6000 + 10 * 7500
               + (m3 - 20) * 9000;
    }

    string tenBieuGia() {
        return "Bac thang";
    }
};


// Bieu gia mot gia co dinh
class MotGia : public BieuGia {
public:
    double tinhTien(int m3) {
        return m3 * 7000;
    }

    string tenBieuGia() {
        return "Mot gia";
    }
};


// Bieu gia theo mua kho
class TheoMuaKho : public BieuGia {
public:
    double tinhTien(int m3) {
        BacThang bg;

        // Gia mua kho cao hon 20% so voi gia bac thang
        return bg.tinhTien(m3) * 1.2;
    }

    string tenBieuGia() {
        return "Theo mua kho";
    }
};

// ==================================================
// PHAN 3: LOP DONG HO NUOC
// ==================================================

class DongHo {
private:
    int chiSo;

public:
    // Khoi tao chi so dong ho
    DongHo(int cs = 0) {
        chiSo = cs;
    }

    // Lay chi so dong ho
    int getChiSo() {
        return chiSo;
    }

    // Nap chong toan tu tru de tinh luong nuoc tieu thu
    int operator-(const DongHo& dh) const {
        return chiSo - dh.chiSo;
    }
};

// ==================================================
// PHAN 4: LOP HOA DON
// ==================================================


// ==================================================
// PHAN 5: LOP FACTORY TAO KHACH HANG
// ==================================================

class KhachHangFactory {
public:
    // Tao doi tuong khach hang theo loai duoc chon
    static KhachHang* taoKhachHang(
        int loai, string ma, string ten, string dc) {

        if (loai == 1) {
            return new KhachHangSinhHoat(ma, ten, dc);
        }

        if (loai == 2) {
            return new HoNgheoNuoc(ma, ten, dc);
        }

        if (loai == 3) {
            return new HoKinhDoanh(ma, ten, dc);
        }

        if (loai == 4) {
            return new HoSanXuat(ma, ten, dc);
        }

        return NULL;
    }
};

// ==================================================
// PHAN 6: LOP QUAN LY NUOC
// ==================================================


// ==================================================
// PHAN 7: CAC HAM NHAP DU LIEU
// ==================================================


// ==================================================
// PHAN 8: HAM MAIN - MENU CHUONG TRINH
// ==================================================

int main() {
    return 0;
}
