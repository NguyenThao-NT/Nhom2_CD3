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

class HoaDon {
private:
    int maHD;

    string maKH;
    string hoTen;
    string loaiKH;

    int chiSoCu;
    int chiSoMoi;
    int soM3;

    double tienNuoc;
    double phiMT;
    double uuDai;
    double tienVAT;
    double tongTien;

    // false: chua thanh toan, true: da thanh toan
    bool daThanhToan;

public:
    // Khoi tao hoa don
    HoaDon() {
        maHD = 0;

        chiSoCu = 0;
        chiSoMoi = 0;
        soM3 = 0;

        tienNuoc = 0;
        phiMT = 0;
        uuDai = 0;
        tienVAT = 0;
        tongTien = 0;

        daThanhToan = false;
    }

    // Tinh cac khoan tien cua hoa don
    void tinhHoaDon(int ma, KhachHang* kh,
                    int cu, int moi, BieuGia* bg) {

        maHD = ma;

        // Lay thong tin khach hang
        maKH = kh->getMaKH();
        hoTen = kh->getHoTen();
        loaiKH = kh->getLoaiKH();

        chiSoCu = cu;
        chiSoMoi = moi;

        // Su dung toan tu tru de tinh so m3 nuoc
        DongHo dhMoi(moi);
        DongHo dhCu(cu);

        soM3 = dhMoi - dhCu;

        // Tinh tien nuoc theo bieu gia dang duoc chon
        tienNuoc = bg->tinhTien(soM3);

        // Tinh phi moi truong
        phiMT = kh->phiMoiTruong(tienNuoc);

        // Tinh so m3 thuoc bac 1
        int m3Bac1 = soM3;

        if (m3Bac1 > 10) {
            m3Bac1 = 10;
        }

        // Tinh phi moi truong cua bac 1
        double phiMTBac1 = m3Bac1 * 6000 * 0.05;

        // Tinh tien duoc uu dai
        uuDai = kh->uuDai(phiMTBac1);

        // Tinh VAT sau khi tru tien uu dai
        tienVAT = (tienNuoc + phiMT - uuDai) * 0.10;

        // Tinh tong tien phai tra
        tongTien = tienNuoc + phiMT - uuDai + tienVAT;
    }

    // Lay ma khach hang
    string getMaKH() {
        return maKH;
    }

    // Lay loai khach hang
    string getLoaiKH() {
        return loaiKH;
    }

    // Lay tong tien hoa don
    double getTongTien() {
        return tongTien;
    }

    // Kiem tra trang thai thanh toan
    bool getTrangThai() {
        return daThanhToan;
    }

    // Chuyen trang thai hoa don thanh da thanh toan
    void thanhToan() {
        daThanhToan = true;
    }

    // Hien thi thong tin hoa don
    void hienThi() {
        cout << "\n========== HOA DON NUOC ==========\n";

        cout << "Ma hoa don: " << maHD << endl;
        cout << "Ma khach hang: " << maKH << endl;
        cout << "Ho ten: " << hoTen << endl;
        cout << "Loai khach hang: " << loaiKH << endl;

        cout << "Chi so cu: " << chiSoCu << endl;
        cout << "Chi so moi: " << chiSoMoi << endl;
        cout << "Luong nuoc tieu thu: " << soM3 << " m3\n";

        cout << "Tien nuoc: " << tienNuoc << " dong\n";
        cout << "Phi moi truong: " << phiMT << " dong\n";
        cout << "Tien uu dai: " << uuDai << " dong\n";
        cout << "Tien VAT: " << tienVAT << " dong\n";
        cout << "Tong tien: " << tongTien << " dong\n";

        if (daThanhToan) {
            cout << "Trang thai: Da thanh toan\n";
        }
        else {
            cout << "Trang thai: Chua thanh toan\n";
        }

        cout << "==================================\n";
    }
};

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

class QuanLyNuoc {
private:
    // Mang luu danh sach khach hang
    KhachHang* dsKH[MAX_KH];

    // Mang luu chi so dong ho cua tung khach hang
    int chiSoCu[MAX_KH];
    int chiSoMoi[MAX_KH];

    // Kiem tra khach hang da nhap chi so hay chua
    bool daNhapChiSo[MAX_KH];

    // Kiem tra khach hang da lap hoa don trong ky hay chua
    bool daLapHoaDon[MAX_KH];

    // Mang luu danh sach hoa don
    HoaDon dsHD[MAX_HD];

    int soLuongKH;
    int soLuongHD;

    // Con tro bieu gia dang duoc su dung
    BieuGia* bieuGia;

public:
    // Khoi tao du lieu ban dau
    QuanLyNuoc() {
        soLuongKH = 0;
        soLuongHD = 0;

        // Mac dinh su dung bieu gia bac thang
        bieuGia = new BacThang();

        for (int i = 0; i < MAX_KH; i++) {
            dsKH[i] = NULL;

            chiSoCu[i] = 0;
            chiSoMoi[i] = 0;

            daNhapChiSo[i] = false;
            daLapHoaDon[i] = false;
        }
    }

    // Giai phong bo nho khi ket thuc chuong trinh
    ~QuanLyNuoc() {
        for (int i = 0; i < soLuongKH; i++) {
            delete dsKH[i];
        }

        delete bieuGia;
    }

    // Tim vi tri khach hang theo ma
    int timKhachHang(string ma) {
        for (int i = 0; i < soLuongKH; i++) {
            if (dsKH[i]->getMaKH() == ma) {
                return i;
            }
        }

        return -1;
    }

    // Them khach hang vao danh sach
    void themKhachHang(KhachHang* kh) {
        if (soLuongKH >= MAX_KH) {
            cout << "Danh sach khach hang da day!\n";
            delete kh;
            return;
        }

        if (timKhachHang(kh->getMaKH()) != -1) {
            cout << "Ma khach hang da ton tai!\n";
            delete kh;
            return;
        }

        dsKH[soLuongKH] = kh;
        soLuongKH++;

        cout << "Them khach hang thanh cong!\n";
    }

    // Hien thi toan bo danh sach khach hang
    void hienThiDanhSachKH() {
        if (soLuongKH == 0) {
            cout << "Chua co khach hang!\n";
            return;
        }

        for (int i = 0; i < soLuongKH; i++) {
            cout << "\nKhach hang thu " << i + 1 << endl;
            dsKH[i]->hienThi();
        }
    }

    // Nhap chi so dong ho cua ky moi
    void nhapChiSo() {
        string ma;

        cout << "Nhap ma khach hang: ";
        getline(cin, ma);

        int vt = timKhachHang(ma);

        if (vt == -1) {
            cout << "Khong tim thay khach hang!\n";
            return;
        }

        int cu, moi;

        // Neu da co chi so ky truoc thi lay lam chi so cu
        if (daNhapChiSo[vt]) {
            cu = chiSoMoi[vt];

            cout << "Chi so cu: " << cu << endl;
        }
        else {
            cout << "Nhap chi so cu: ";

            if (!(cin >> cu)) {
                cin.clear();
                cin.ignore(10000, '\n');

                cout << "Chi so khong hop le!\n";
                return;
            }
        }

        cout << "Nhap chi so moi: ";

        if (!(cin >> moi)) {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Chi so khong hop le!\n";
            return;
        }

        cin.ignore(10000, '\n');

        // Kiem tra chi so dong ho
        if (cu < 0 || moi < cu) {
            cout << "Chi so moi phai lon hon hoac bang chi so cu!\n";
            return;
        }

        chiSoCu[vt] = cu;
        chiSoMoi[vt] = moi;

        daNhapChiSo[vt] = true;

        // Bat dau ky moi nen cho phep lap hoa don moi
        daLapHoaDon[vt] = false;

        cout << "Nhap chi so thanh cong!\n";
    }

    // Lap hoa don cho mot khach hang
    void lapHoaDonMotKhach() {
        string ma;

        cout << "Nhap ma khach hang: ";
        getline(cin, ma);

        int vt = timKhachHang(ma);

        if (vt == -1) {
            cout << "Khong tim thay khach hang!\n";
            return;
        }

        if (!daNhapChiSo[vt]) {
            cout << "Khach hang chua nhap chi so dong ho!\n";
            return;
        }

        if (daLapHoaDon[vt]) {
            cout << "Khach hang da co hoa don trong ky nay!\n";
            return;
        }

        if (soLuongHD >= MAX_HD) {
            cout << "Danh sach hoa don da day!\n";
            return;
        }

        HoaDon hd;

        hd.tinhHoaDon(
            soLuongHD + 1,
            dsKH[vt],
            chiSoCu[vt],
            chiSoMoi[vt],
            bieuGia
        );

        dsHD[soLuongHD] = hd;
        soLuongHD++;

        daLapHoaDon[vt] = true;

        hd.hienThi();
    }

    // Lap hoa don cho tat ca khach hang da nhap chi so
    void lapHoaDonToanBo() {
        bool coHoaDon = false;

        for (int i = 0; i < soLuongKH; i++) {
            // Bo qua khach hang chua co chi so
            if (!daNhapChiSo[i]) {
                continue;
            }

            // Bo qua khach hang da lap hoa don trong ky
            if (daLapHoaDon[i]) {
                continue;
            }

            if (soLuongHD >= MAX_HD) {
                cout << "Danh sach hoa don da day!\n";
                break;
            }

            HoaDon hd;

            hd.tinhHoaDon(
                soLuongHD + 1,
                dsKH[i],
                chiSoCu[i],
                chiSoMoi[i],
                bieuGia
            );

            dsHD[soLuongHD] = hd;
            soLuongHD++;

            daLapHoaDon[i] = true;

            hd.hienThi();

            coHoaDon = true;
        }

        if (!coHoaDon) {
            cout << "Khong co khach hang nao can lap hoa don!\n";
        }
    }

    // Thay doi bieu gia khi chuong trinh dang chay
    void doiBieuGia() {
        cout << "\n1. Bieu gia bac thang\n";
        cout << "2. Bieu gia mot gia\n";
        cout << "3. Bieu gia theo mua kho\n";

        int chon;

        cout << "Chon bieu gia: ";

        if (!(cin >> chon)) {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Du lieu khong hop le!\n";
            return;
        }

        cin.ignore(10000, '\n');

        BieuGia* bgMoi = NULL;

        if (chon == 1) {
            bgMoi = new BacThang();
        }
        else if (chon == 2) {
            bgMoi = new MotGia();
        }
        else if (chon == 3) {
            bgMoi = new TheoMuaKho();
        }
        else {
            cout << "Lua chon khong hop le!\n";
            return;
        }

        // Xoa bieu gia cu va thay bang bieu gia moi
        delete bieuGia;
        bieuGia = bgMoi;

        cout << "Doi bieu gia thanh cong!\n";
    }

    // Hien thi danh sach khach hang con hoa don chua thanh toan
    void danhSachHoNo() {
        bool timThay = false;

        cout << "\n========== DANH SACH HO NO ==========\n";

        for (int i = 0; i < soLuongHD; i++) {
            if (!dsHD[i].getTrangThai()) {
                cout << "Ma khach hang: " << dsHD[i].getMaKH() << endl;

                cout << "Loai khach hang: "
                     << dsHD[i].getLoaiKH() << endl;

                cout << "So tien no: "
                     << dsHD[i].getTongTien() << " dong\n";

                cout << "-----------------------------\n";

                timThay = true;
            }
        }

        if (!timThay) {
            cout << "Khong co khach hang nao dang no!\n";
        }
    }

    // Thanh toan cac hoa don chua thanh toan cua mot khach hang
    void thanhToanHoaDon() {
        string ma;

        cout << "Nhap ma khach hang: ";
        getline(cin, ma);

        bool timThay = false;

        for (int i = 0; i < soLuongHD; i++) {
            if (dsHD[i].getMaKH() == ma &&
                !dsHD[i].getTrangThai()) {

                dsHD[i].thanhToan();
                timThay = true;
            }
        }

        if (timThay) {
            cout << "Thanh toan hoa don thanh cong!\n";
        }
        else {
            cout << "Khong tim thay hoa don chua thanh toan!\n";
        }
    }

    // Thong ke tong tien da thu theo loai khach hang
    void thongKeTongThu() {
        double tongSH = 0;
        double tongNgheo = 0;
        double tongKD = 0;
        double tongSX = 0;
        double tongTatCa = 0;

        for (int i = 0; i < soLuongHD; i++) {
            // Chi tinh cac hoa don da thanh toan
            if (!dsHD[i].getTrangThai()) {
                continue;
            }

            double tien = dsHD[i].getTongTien();

            tongTatCa += tien;

            if (dsHD[i].getLoaiKH() == "Sinh hoat") {
                tongSH += tien;
            }
            else if (dsHD[i].getLoaiKH() == "Ho ngheo") {
                tongNgheo += tien;
            }
            else if (dsHD[i].getLoaiKH() == "Kinh doanh") {
                tongKD += tien;
            }
            else if (dsHD[i].getLoaiKH() == "San xuat") {
                tongSX += tien;
            }
        }

        cout << "\n========== THONG KE TONG THU ==========\n";

        cout << "Thu tu sinh hoat: " << tongSH << " dong\n";
        cout << "Thu tu ho ngheo: " << tongNgheo << " dong\n";
        cout << "Thu tu kinh doanh: " << tongKD << " dong\n";
        cout << "Thu tu san xuat: " << tongSX << " dong\n";

        cout << "Tong tien da thu: " << tongTatCa << " dong\n";

        cout << "=======================================\n";
    }
};

// ==================================================
// PHAN 7: CAC HAM NHAP DU LIEU
// ==================================================

// Ham nhap so nguyen va kiem tra du lieu
int nhapSo(string thongBao) {
    int x;

    while (true) {
        cout << thongBao;

        if (cin >> x) {
            cin.ignore(10000, '\n');
            return x;
        }

        // Neu nhap sai thi xoa loi va nhap lai
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Du lieu khong hop le! Vui long nhap lai.\n";
    }
}


// Ham nhap chuoi co the chua khoang trang
string nhapChuoi(string thongBao) {
    string s;

    cout << thongBao;
    getline(cin, s);

    return s;
}


// Ham nhap va tao khach hang moi
void themKhachHang(QuanLyNuoc& ql) {
    string ma, ten, dc;
    int loai;

    cout << "\n========== THEM KHACH HANG ==========\n";

    ma = nhapChuoi("Nhap ma khach hang: ");
    ten = nhapChuoi("Nhap ho ten: ");
    dc = nhapChuoi("Nhap dia chi: ");

    cout << "\n1. Khach hang sinh hoat\n";
    cout << "2. Ho ngheo\n";
    cout << "3. Ho kinh doanh\n";
    cout << "4. Ho san xuat\n";

    loai = nhapSo("Chon loai khach hang: ");

    // Goi Factory de tao doi tuong khach hang
    KhachHang* kh = KhachHangFactory::taoKhachHang(
        loai, ma, ten, dc
    );

    if (kh == NULL) {
        cout << "Loai khach hang khong hop le!\n";
        return;
    }

    ql.themKhachHang(kh);
}

// ==================================================
// PHAN 8: HAM MAIN - MENU CHUONG TRINH
// ==================================================

int main() {
    QuanLyNuoc ql;

    int chon = -1;

    do {
        cout << "\n========== QUAN LY HOA DON NUOC ==========\n";

        cout << "1. Them khach hang\n";
        cout << "2. Nhap chi so dong ho ky moi\n";
        cout << "3. Tinh va in hoa don mot khach hang\n";
        cout << "4. Tinh hoa don toan bo\n";
        cout << "5. Doi bieu gia\n";
        cout << "6. Danh sach ho no\n";
        cout << "7. Thong ke tong thu\n";
        cout << "8. Hien thi danh sach khach hang\n";
        cout << "9. Thanh toan hoa don\n";
        cout << "0. Thoat\n";

        chon = nhapSo("Nhap lua chon: ");

        switch (chon) {
        case 1:
            // Them khach hang moi
            themKhachHang(ql);
            break;

        case 2:
            // Nhap chi so dong ho cua ky moi
            ql.nhapChiSo();
            break;

        case 3:
            // Lap hoa don cho mot khach hang
            ql.lapHoaDonMotKhach();
            break;

        case 4:
            // Lap hoa don cho tat ca khach hang
            ql.lapHoaDonToanBo();
            break;

        case 5:
            // Thay doi bieu gia nuoc
            ql.doiBieuGia();
            break;

        case 6:
            // Hien thi danh sach khach hang con no
            ql.danhSachHoNo();
            break;

        case 7:
            // Thong ke tong tien da thu
            ql.thongKeTongThu();
            break;

        case 8:
            // Hien thi danh sach khach hang
            ql.hienThiDanhSachKH();
            break;

        case 9:
            // Cap nhat trang thai thanh toan hoa don
            ql.thanhToanHoaDon();
            break;

        case 0:
            cout << "Ket thuc chuong trinh!\n";
            break;

        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);

    return 0;
}
