#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cstdlib>

using namespace std;

// =========================================================================
// 1. GLOBAL ENUMERATIONS & DATA STRUCTURES (DATA LAYER)
// =========================================================================

enum UserRole
{
    ADMIN,
    KASIR,
    GUDANG,
    CUSTOMER
};

enum OrderMode
{
    ONLINE,
    OFFLINE
};
//Inez
// Tambahkan Struct Baru 
struct Akun{
    string username;
    string password;
    UserRole role;
};

struct MenuProduk{
    string idMenu;
    string namaMenu;
    double harga;
    bool tersedia;
};
//dian
// Fitur 5, 6, 7: Struktur Data Komponen Bahan Baku Split Logic
struct BahanBaku {
    string idBahan;
    string namaBahan;
    int kategori; // 1: Bahan Inti (Es Krim), 2: Topping & Pelengkap, 3: Pendukung (Cup/Sendok)
    double stokTersedia;
    string satuan;
    double hargaBeli;
    string spesifikasiKhusus; // Suhu Ideal / Tanggal Expired / Batas Restock
};

// Fitur 8: Data Supplier & Histori Restock Bahan Baku 
struct SupplierRecord {
    string idSupplier;
    string namaSupplier;
    string idBahanSuplai;
    string tanggalRestock;
    double jumlahSuplai;
};

// Fitur 3: Data Kompensasi Gaji HR Karyawan
struct GajiKaryawan {
    string username;
    double gajiPokokPerJam;
    int totalJamKerja;
    double bonusPerforma;
};

// Fitur 4: Sistem Record Shift Kerja & Arus Kas Kasir
struct ShiftKerja {
    string idShift;
    string namaStaff;
    double uangModalAwal;
    double uangFisikAkhir;
    bool isClosed;
};

// Fitur 11: Node Linked List untuk Sistem Antrean Keranjang Belanja Pelanggan
struct KeranjangNode {
    string namaMenu;
    int kuantitas;
    double subTotal;
    KeranjangNode* next;
    
    KeranjangNode(string menu, int qty, double price) 
        : namaMenu(menu), kuantitas(qty), subTotal(price), next(NULL) {}
};

// =========================================================================
// 2. ENGINE UTALITAS: UI TERMINAL & HANDLING INPUT BUFFER (Fitur 16)
// =========================================================================

class UIEngine {
public:
    static void bersihkanLayar() {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
    }

    static void cetakHeader(string judul) {
        cout << "========================================================================\n";
        cout << "                 ENTERPRISE SYSTEM MIXUE GIWANGAN                      \n";
        cout << "========================================================================\n";
        cout << " WORKSPACE / FITUR: " << left << setw(51) << judul << "\n";
        cout << "========================================================================\n";
    }

    static void tampilkanPesanSistem(string pesan, bool isSuccess) {
        cout << "\n [SYSTEM LOG] " << (isSuccess ? "SUCCESS: " : "ERROR: ") << pesan << "\n";
    }

    static void amankanInputInteger(int &variabel) {
        while (!(cin >> variabel) || variabel < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " [!] Input salah. Silakan masukkan angka integer positif: ";
        }
    }

    static void amankanInputDouble(double &variabel) {
        while (!(cin >> variabel) || variabel < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << " [!] Input salah. Silakan masukkan nominal angka yang valid: ";
        }
    }
};

// =========================================================================
// 3. ENGINE UTAMA: MANAJEMEN DATA INTEGRITY & CORE KERNEL (Fitur 15)
// =========================================================================

class CoreDataEngine {

	
public:
	vector<Akun> daftarAkun;
	vector<MenuProduk> daftarMenu;
    vector<BahanBaku> inventorisGudang;
    vector<GajiKaryawan> databaseHR;
    vector<SupplierRecord> dataSupplier;
    vector<ShiftKerja> historiShift;

    // Fitur 15: Engine Sinkronisasi Multi-File.txt (Data Integrity)
    void sinkronisasiMultiFile() {
        // 1. Muat / Tulis Data Stok Gudang
        ifstream fileStokIn("stok_bahan.txt");
        if (fileStokIn.is_open()) {
            inventorisGudang.clear();
            BahanBaku temp;
            while (fileStokIn >> temp.kategori >> temp.idBahan >> temp.namaBahan >> temp.stokTersedia >> temp.satuan >> temp.hargaBeli >> temp.spesifikasiKhusus) {
                inventorisGudang.push_back(temp);
            }
            fileStokIn.close();
        } else {
            // Jika file tidak ada, buat dummy data awal agar program langsung bisa dicoba
            ofstream fileStokOut("stok_bahan.txt");
            fileStokOut << "1 B01 Susu_Liquid_Es_Krim 150000.00 ml 50.00 Temp_4_C\n"
                        << "2 T01 Oreo_Crumbs 25000.00 gram 120.00 Exp_31-12-2026\n"
                        << "3 P01 Cup_Plastik_Mixue 500.00 pcs 300.00 Min_Limit_100\n"
                        << "3 P02 Sendok_Plastik 600.00 pcs 150.00 Min_Limit_100\n";
            fileStokOut.close();
            sinkronisasiMultiFile();
            
        }

        // 2. Muat / Tulis Data Database Kepegawaian & Gaji HR
        ifstream fileGajiIn("gaji_hr.txt");
        if (fileGajiIn.is_open()) {
            databaseHR.clear();
            GajiKaryawan tempGaji;
            while (fileGajiIn >> tempGaji.username >> tempGaji.gajiPokokPerJam >> tempGaji.totalJamKerja >> tempGaji.bonusPerforma) {
                databaseHR.push_back(tempGaji);
            }
            fileGajiIn.close();
        } else {
            ofstream fileGajiOut("gaji_hr.txt");
            fileGajiOut << "admin_dian 50000.00 160 5000000.00\n"
                        << "kasir_budi 25000.00 172 2000000.00\n";
            fileGajiOut.close();
            sinkronisasiMultiFile();
        }
    }

    void simpanStokKeFile() {
        ofstream fileStokOut("stok_bahan.txt", ios::trunc);
        for (size_t i = 0; i < inventorisGudang.size(); ++i) {
            fileStokOut << inventorisGudang[i].kategori << " "
                        << inventorisGudang[i].idBahan << " "
                        << inventorisGudang[i].namaBahan << " "
                        << inventorisGudang[i].stokTersedia << " "
                        << inventorisGudang[i].satuan << " "
                        << inventorisGudang[i].hargaBeli << " "
                        << inventorisGudang[i].spesifikasiKhusus << "\n";
        }
        fileStokOut.close();
    }

    void simpanGajiKeFile() {
        ofstream fileGajiOut("gaji_hr.txt", ios::trunc);
        for (size_t i = 0; i < databaseHR.size(); ++i) {
            fileGajiOut << databaseHR[i].username << " "
                        << databaseHR[i].gajiPokokPerJam << " "
                        << databaseHR[i].totalJamKerja << " "
                        << databaseHR[i].bonusPerforma << "\n";
        }
        fileGajiOut.close();
    }
    
    //Inez 
    //Tambahkan Function
  void simpanAkun()
{
    ofstream file("akun.txt");

    for(size_t i=0;i<daftarAkun.size();i++)
    {
        file<<daftarAkun[i].username<<" "
            <<daftarAkun[i].password<<" "
            <<(int)daftarAkun[i].role
            <<endl;
    }

    file.close();
}
void simpanMenu()
{
    ofstream file("menu.txt");

    for(size_t i=0;i<daftarMenu.size();i++)
    {
        file
        <<daftarMenu[i].idMenu<<" "
        <<daftarMenu[i].namaMenu<<" "
        <<daftarMenu[i].harga<<" "
        <<daftarMenu[i].tersedia
        <<endl;
    }

    file.close();
}
void loadMenu()
{
    ifstream file("menu.txt");

    if(file.is_open())
    {
        daftarMenu.clear();

        MenuProduk temp;

        while(file>>
              temp.idMenu>>
              temp.namaMenu>>
              temp.harga>>
              temp.tersedia)
        {
            daftarMenu.push_back(temp);
        }

        file.close();
    }
    else
    {
        ofstream out("menu.txt");

        out<<"M001 Oreo_Sundae 16000 1"<<endl;
        out<<"M002 Ice_Cream_Cone 8000 1"<<endl;
        out<<"M003 Strawberry_Shake 18000 1"<<endl;

        out.close();

        loadMenu();
    }
}
//dian
void loadAkun()
{
    ifstream file("akun.txt");

    if(file.is_open())
    {
        daftarAkun.clear();

        Akun a;

        int role;

        while(file>>a.username>>a.password>>role)
        {
            a.role=(UserRole)role;

            daftarAkun.push_back(a);
        }

        file.close();
    }
    else
    {
        ofstream out("akun.txt");

        out<<"admin admin123 0"<<endl;
        out<<"kasir01 kasir123 1"<<endl;
        out<<"gudang01 gudang123 2"<<endl;

        out.close();

        loadAkun();
    }
}
//inez 
bool login(string username,string password,Akun &hasil)
{
    for(size_t i=0;i<daftarAkun.size();i++)
    {
        if(daftarAkun[i].username==username &&
           daftarAkun[i].password==password)
        {
            hasil=daftarAkun[i];
            return true;
        }
    }

    return false;
}
bool usernameSudahAda(string username)
{
    for(size_t i=0;i<daftarAkun.size();i++)
    {
        if(daftarAkun[i].username==username)
        {
            return true;
        }
    }

    return false;
}
void registrasiAkun()
{
    Akun a;

    cout<<"Username : ";
    cin>>a.username;

    if(usernameSudahAda(a.username))
    {
        cout<<"Username sudah digunakan"<<endl;
        system("pause");
        return;
    }

    cout<<"Password : ";
    cin>>a.password;

    int role;

    cout<<"Role"<<endl;
    cout<<"0 Admin"<<endl;
    cout<<"1 Kasir"<<endl;
    cout<<"2 Gudang"<<endl;
		    do
		{
		    cin>>role;
		
		    if(role<0 || role>2)
		    {
		        cout<<"Role hanya 0-2 : ";
		    }

			}while(role<0 || role>2);

    a.role=(UserRole)role;

    daftarAkun.push_back(a);

    simpanAkun();

    cout<<"Akun berhasil dibuat"<<endl;

    system("pause");
}
//inez
void gantiPassword()
{
    string user;
    string lama;
    string baru;

    cout<<"Username : ";
    cin>>user;

    for(size_t i=0;i<daftarAkun.size();i++)
    {
        if(daftarAkun[i].username==user)
        {
            cout<<"Password Lama : ";
            cin>>lama;

            if(daftarAkun[i].password!=lama)
            {
                cout<<"Password lama salah"<<endl;
                system("pause");
                return;
            }

            cout<<"Password Baru : ";
            cin>>baru;

            daftarAkun[i].password=baru;

            simpanAkun();

            cout<<"Password berhasil diubah"<<endl;

            system("pause");

            return;
        }
    }

    cout<<"Username tidak ditemukan"<<endl;

    system("pause");
}
//inez
void cariPegawai()
{
    string user;

    cout<<"Masukkan Username Pegawai : ";
    cin>>user;

    bool ketemu=false;

    for(size_t i=0;i<databaseHR.size();i++)
    {
        if(databaseHR[i].username==user)
        {
            cout<<"\n===== DATA PEGAWAI ====="<<endl;
            cout<<"Username      : "<<databaseHR[i].username<<endl;
            cout<<"Gaji/Jam      : "<<databaseHR[i].gajiPokokPerJam<<endl;
            cout<<"Jam Kerja     : "<<databaseHR[i].totalJamKerja<<endl;
			cout<<"Bonus         : "<<databaseHR[i].bonusPerforma<<endl;

            ketemu=true;
            break;
        }
    }

    if(!ketemu)
    {
        cout<<"Pegawai tidak ditemukan."<<endl;
    }

    system("pause");
}
//inez
void editGaji()
{
    string user;

    cout<<"Username Pegawai : ";
    cin>>user;

    for(size_t i=0;i<databaseHR.size();i++)
    {
        if(databaseHR[i].username==user)
        {
            cout<<"Gaji Lama : "<<databaseHR[i].gajiPokokPerJam<<endl;

            cout<<"Gaji Baru : ";
            cin>>databaseHR[i].gajiPokokPerJam;

            simpanGajiKeFile();

            cout<<"Gaji berhasil diubah."<<endl;

            system("pause");

            return;
        }
    }

    cout<<"Pegawai tidak ditemukan."<<endl;

    system("pause");
}
//inez
void tambahBonus()
{
    string user;

    cout<<"Username Pegawai : ";
    cin>>user;

    for(size_t i=0;i<databaseHR.size();i++)
    {
        if(databaseHR[i].username==user)
        {
            double bonus;

            cout<<"Bonus : ";

            cin>>bonus;

            databaseHR[i].bonusPerforma += bonus;

            simpanGajiKeFile();

            cout<<"Bonus berhasil ditambahkan."<<endl;

            system("pause");

            return;
        }
    }

    cout<<"Pegawai tidak ditemukan."<<endl;

    system("pause");
}
//inez
void hapusPegawai()
{
    string user;

    cout<<"Username Pegawai : ";
    cin>>user;

    for(size_t i=0;i<databaseHR.size();i++)
    {
        if(databaseHR[i].username==user)
        {
            char pilih;

            cout<<"Yakin ingin menghapus? (Y/T) : ";
            cin>>pilih;

            if(pilih=='Y'||pilih=='y')
            {
                databaseHR.erase(databaseHR.begin()+i);

                simpanGajiKeFile();

                cout<<"Pegawai berhasil dihapus."<<endl;
            }

            system("pause");

            return;
        }
    }

    cout<<"Pegawai tidak ditemukan."<<endl;

    system("pause");
}
//inez
void totalPengeluaranGaji()
{
    double total=0;

    for(size_t i=0;i<databaseHR.size();i++)
    {
        double gaji=
		(databaseHR[i].gajiPokokPerJam*
		 databaseHR[i].totalJamKerja)
		+databaseHR[i].bonusPerforma;

        total+=gaji;
    }

    cout<<endl;

    cout<<"===================================="<<endl;
    cout<<"TOTAL PENGELUARAN GAJI"<<endl;
    cout<<"===================================="<<endl;

    cout<<"Rp "<<fixed<<setprecision(2)<<total<<endl;

    cout<<"===================================="<<endl;

    system("pause");
}
//inez
void hapusAkun()
{
    string user;

    cout<<"Username : ";

    cin>>user;

    for(size_t i=0;i<daftarAkun.size();i++)
    {
        if(daftarAkun[i].username==user)
        {
            char yakin;

			cout<<"Yakin ingin menghapus akun? (Y/T) : ";
			
			cin>>yakin;
			
			if(yakin!='Y' && yakin!='y')
			{
			    return;
			}
			daftarAkun.erase(daftarAkun.begin()+i);

            simpanAkun();

            cout<<"Akun berhasil dihapus"<<endl;

            system("pause");

            return;
        }
    }

    cout<<"Username tidak ditemukan"<<endl;

    system("pause");
}
//inez
void tampilkanSemuaAkun()
{
    cout<<"=============================================="<<endl;
    cout<<"DAFTAR AKUN SISTEM"<<endl;
    cout<<"=============================================="<<endl;

    if(daftarAkun.empty())
    {
        cout<<"Belum ada akun."<<endl;
        return;
    }

    for(size_t i=0;i<daftarAkun.size();i++)
    {
        cout<<i+1<<". ";
        cout<<"Username : "<<daftarAkun[i].username;

        cout<<" | Role : ";

        if(daftarAkun[i].role==ADMIN)
            cout<<"ADMIN";
        else if(daftarAkun[i].role==KASIR)
            cout<<"KASIR";
        else if(daftarAkun[i].role==GUDANG)
            cout<<"GUDANG";
        else
            cout<<"CUSTOMER";

        cout<<endl;
    }

    cout<<"=============================================="<<endl;
}
//inez
void tampilDashboard()
{
    UIEngine::bersihkanLayar();

    UIEngine::cetakHeader("DASHBOARD SISTEM");

    cout<<"========================================"<<endl;
    cout<<"Jumlah Akun        : "<<daftarAkun.size()<<endl;
    cout<<"Jumlah Menu        : "<<daftarMenu.size()<<endl;
    cout<<"Jumlah Pegawai     : "<<databaseHR.size()<<endl;
    cout<<"Jumlah Supplier    : "<<dataSupplier.size()<<endl;
    cout<<"Jumlah Bahan Baku  : "<<inventorisGudang.size()<<endl;
    cout<<"Jumlah Shift       : "<<historiShift.size()<<endl;
    cout<<"========================================"<<endl;

    system("pause");
}
//inez
void cariMenu()
{
    string id;

    cout<<"Masukkan ID Menu : ";
    cin>>id;

    for(size_t i=0;i<daftarMenu.size();i++)
    {
        if(daftarMenu[i].idMenu==id)
        {
            cout<<"ID        : "<<daftarMenu[i].idMenu<<endl;
            cout<<"Nama      : "<<daftarMenu[i].namaMenu<<endl;
            cout<<"Harga     : "<<daftarMenu[i].harga<<endl;
            cout<<"Status    : "<<(daftarMenu[i].tersedia?"Tersedia":"Kosong")<<endl;

            system("pause");
            return;
        }
    }

    cout<<"Menu tidak ditemukan"<<endl;

    system("pause");
}
//inez
void editHargaMenu()
{
    string id;

    cout<<"ID Menu : ";
    cin>>id;

    for(size_t i=0;i<daftarMenu.size();i++)
    {
        if(daftarMenu[i].idMenu==id)
        {
            cout<<"Harga Lama : "<<daftarMenu[i].harga<<endl;

            cout<<"Harga Baru : ";
            cin>>daftarMenu[i].harga;

            simpanMenu();

            cout<<"Harga berhasil diubah"<<endl;

            system("pause");
            return;
        }
    }

    cout<<"Menu tidak ditemukan"<<endl;

    system("pause");
}
//inez
void hapusMenu()
{
    string id;

    cout<<"ID Menu : ";
    cin>>id;

    for(size_t i=0;i<daftarMenu.size();i++)
    {
        if(daftarMenu[i].idMenu==id)
        {
            daftarMenu.erase(daftarMenu.begin()+i);

            simpanMenu();

            cout<<"Menu berhasil dihapus"<<endl;

            system("pause");
            return;
        }
    }

    cout<<"Menu tidak ditemukan"<<endl;

    system("pause");
}
//inez
void totalNilaiStok()
{
    double total=0;

    for(size_t i=0;i<inventorisGudang.size();i++)
    {
        total += inventorisGudang[i].stokTersedia *
                 inventorisGudang[i].hargaBeli;
    }

    cout<<"===================================="<<endl;
    cout<<"TOTAL NILAI STOK"<<endl;
    cout<<"===================================="<<endl;
    cout<<"Rp "<<fixed<<setprecision(2)<<total<<endl;
    cout<<"===================================="<<endl;

    system("pause");
}
};

// =========================================================================
// 4. INTERFACE WORKSPACE ROLE BERBASIS OOP MULTI-LEVEL SECURITY (Fitur 1)
// =========================================================================

class WorkspaceInterface {
protected:
    string loggedInUser;
    UserRole userRole;
public:
    WorkspaceInterface(string username, UserRole role) : loggedInUser(username), userRole(role) {}
    virtual ~WorkspaceInterface() {}
    virtual void tampilkanMenuUtama(CoreDataEngine& engine) = 0;
};

// -------------------------------------------------------------------------
// Sub-Class 1: ADMINISTRATOR WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class AdminInterface : public WorkspaceInterface {
public:
   AdminInterface(string username)
    : WorkspaceInterface(username, ADMIN) {}
   

    void tampilkanMenuUtama(CoreDataEngine& engine) {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("WORKSPACE UTAMA - ADMINISTRATOR");
            cout << " [1] Registrasi & Verifikasi Akun Staff Baru \n"
                 << " [2] Manajemen & Kalkulasi Gaji Karyawan\n"
                 << " [3] Audit Histori Shift & Sinkronisasi Kas\n"
                 << " [4] Manajemen Supplier & Histori Pengiriman Restock\n"
                 << " [5] Lihat Log Laporan Keuangan Toko Global\n"
                 << " [6] Tambah / Entry Ragam Varian Barang Baru\n"
                 << " [7] Keluar Logged In Workspace (Logout)\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-7): ";
            UIEngine::amankanInputInteger(pilihan);
            
            if (pilihan == 1) {
                
				{
    			int sub;
				do
    			{
       			UIEngine::bersihkanLayar();
				UIEngine::cetakHeader("REGISTRASI & VERIFIKASI AKUN");
				cout<<"1. Registrasi Akun Baru"<<endl;
		        cout<<"2. Lihat Semua Akun"<<endl;
		        cout<<"3. Ganti Password"<<endl;
		        cout<<"4. Hapus Akun"<<endl;
		        cout<<"5. Kembali"<<endl;
			        cout<<endl;
			        cout<<"Pilih : ";
			        UIEngine::amankanInputInteger(sub);
			        switch(sub)
			        {
			            case 1:
			
			                engine.registrasiAkun();
			
			                break;
			
			            case 2:
			
			                engine.tampilkanSemuaAkun();
			
			                system("pause");
			
			                break;
			
			            case 3:
			
			                engine.gantiPassword();
			
			                break;
			
			            case 4:
			
			                engine.hapusAkun();
			
			                break;
			
			            case 5:
			
			                break;
			
			            default:
			
			                cout<<"Menu tidak tersedia"<<endl;
			
			                system("pause");
			        }
			
			    }while(sub!=5);
				}
			            }
            else if (pilihan == 2) {
                int subMenu;
			do
			{
			    UIEngine::bersihkanLayar();
			
			    cout<<"===== MANAJEMEN GAJI ====="<<endl;
			
			    cout<<"1. Lihat Data Pegawai"<<endl;
			    cout<<"2. Cari Pegawai"<<endl;
			    cout<<"3. Edit Gaji"<<endl;
			    cout<<"4. Tambah Bonus"<<endl;
			    cout<<"5. Hapus Pegawai"<<endl;
			    cout<<"6. Total Pengeluaran"<<endl;
			    cout<<"7. Kembali"<<endl;
			
			    cout<<"Pilih : ";
			
			    cin>>subMenu;
			
			    switch(subMenu)
			    {
			        case 1:
			
			            // panggil kode lama
			
			            break;
			
			        case 2:
			
			            engine.cariPegawai();
			
			            break;
			
			        case 3:
			
			            engine.editGaji();
			
			            break;
			
			        case 4:
			
			            engine.tambahBonus();
			
			            break;
			
			        case 5:
			
			            engine.hapusPegawai();
			
			            break;
			
			        case 6:
			
			            engine.totalPengeluaranGaji();
			
			            break;
			
			    }
			
			}while(subMenu!=7);
            }
            else if (pilihan == 3) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 4 - AUDIT SISTEM SHIFT KERJA KASIR");
                if (engine.historiShift.empty()) {
                    cout << " [!] Belum ada riwayat aktivitas penutupan shift untuk hari ini.\n";
                } else {
                    for (size_t i = 0; i < engine.historiShift.size(); ++i) {
                        cout << " Shift ID: " << engine.historiShift[i].idShift 
                             << " | Operator: " << engine.historiShift[i].namaStaff
                             << " | Modal: Rp " << engine.historiShift[i].uangModalAwal
                             << " | Saldo Akhir Cash: Rp " << engine.historiShift[i].uangFisikAkhir
                             << " | Status: Closed\n";
                    }
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 4) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 8 - MANAGEMENT SUPPLIER & LOGISTIK");
                if (engine.dataSupplier.empty()) {
                    cout << " [!] Belum ada record histori pengiriman logistik supplier.\n";
                } else {
                    for (size_t i = 0; i < engine.dataSupplier.size(); ++i) {
                        cout << " Supplier ID: " << engine.dataSupplier[i].idSupplier
                             << " | Vendor: " << engine.dataSupplier[i].namaSupplier
                             << " | Item: " << engine.dataSupplier[i].idBahanSuplai
                             << " | Vol: " << engine.dataSupplier[i].jumlahSuplai
                             << " | Tgl: " << engine.dataSupplier[i].tanggalRestock << "\n";
                    }
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 5) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 13 - AUDIT LAPORAN KEUANGAN TEKS (.TXT)");
                ifstream logFile("laporan_keuangan.txt");
                if (logFile.is_open()) {
                    string line;
                    while (getline(logFile, line)) cout << line << "\n";
                    logFile.close();
                } else {
                    cout << " [!] Berkas catatan jurnal laporan keuangan kosong / belum terbentuk.\n";
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 6) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 14 - ENTRY RAGAM VARIAN BARANG BARU");
                BahanBaku baru;
                cout << " Kategori [1:Inti, 2:Topping, 3:Pendukung]: "; UIEngine::amankanInputInteger(baru.kategori);
                cout << " Masukkan ID Unik Komponen Baru      : "; cin >> baru.idBahan;
                cout << " Masukkan Nama Komponen (Underscore_): "; cin >> baru.namaBahan;
                cout << " Masukkan Kapasitas Kuantitas Stok   : "; UIEngine::amankanInputDouble(baru.stokTersedia);
                cout << " Masukkan Satuan Ukur (ml/gram/pcs)  : "; cin >> baru.satuan;
                cout << " Masukkan Estimasi Harga Beli Satuan : Rp "; UIEngine::amankanInputDouble(baru.hargaBeli);
                cout << " Atribut Spesifikasi Kondisi Bahan   : "; cin >> baru.spesifikasiKhusus;
                
                engine.inventorisGudang.push_back(baru);
                engine.simpanStokKeFile();
                UIEngine::tampilkanPesanSistem("Varian Komponen Bahan Gudang Berhasil Didaftarkan!", true);
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 7);
    }
    
    void dashboard(CoreDataEngine &engine)
{
    UIEngine::bersihkanLayar();

    UIEngine::cetakHeader("DASHBOARD ADMIN");

    cout<<"============================"<<endl;

    cout<<"Jumlah Pegawai : "
        <<engine.databaseHR.size()<<endl;

    cout<<"Jumlah Supplier : "
        <<engine.dataSupplier.size()<<endl;

    cout<<"Jumlah Menu : "
        <<engine.daftarMenu.size()<<endl;

    cout<<"Jumlah Barang : "
        <<engine.inventorisGudang.size()<<endl;

    cout<<"============================"<<endl;

    cout<<endl;

    system("pause");
}
};

// -------------------------------------------------------------------------
// Sub-Class 2: STAF KASIR WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class KasirInterface : public WorkspaceInterface {
private:
    ShiftKerja shiftAktif;
public:
    KasirInterface(string username)
    : WorkspaceInterface(username, KASIR)
{
    shiftAktif.isClosed = true;
}

    void tampilkanMenuUtama(CoreDataEngine& engine) override {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("WORKSPACE OPERASIONAL - WORKSTATION KASIR");
            cout << " [1] Buka Sesi Shift Kerja / Open Shift\n"
                 << " [2] Validasi Pembayaran, Pajak, & Kembalian Transaksi\n"
                 << " [3] Cetak Struk Belanja Nota Transaksi Toko (.txt)\n"
                 << " [4] Tutup Sesi Shift Kerja / Close Shift\n"
                 << " [5] Logout dari Meja Kasir\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-5): ";
            UIEngine::amankanInputInteger(pilihan);

            if (pilihan == 1) {
                if (!shiftAktif.isClosed) {
                    UIEngine::tampilkanPesanSistem("Sesi shift Anda sebelumnya masih berjalan!", false);
                } else {
                    char nomor[10];
					sprintf(nomor,"%d",rand()%900+100);

					shiftAktif.idShift="SHF-";
					shiftAktif.idShift+=nomor;
                    shiftAktif.namaStaff = loggedInUser;
                    cout << " Masukkan Nominal Saldo Kas Laci Modal Awal: Rp ";
                    UIEngine::amankanInputDouble(shiftAktif.uangModalAwal);
                    shiftAktif.uangFisikAkhir = shiftAktif.uangModalAwal;
                    shiftAktif.isClosed = false;
                    UIEngine::tampilkanPesanSistem("Sesi Shift " + shiftAktif.idShift + " Berhasil Dibuka!", true);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 2 || pilihan == 3) {
                if (shiftAktif.isClosed) {
                    UIEngine::tampilkanPesanSistem("Peringatan! Anda harus membuka shift kerja terlebih dahulu.", false);
                    cin.ignore(10000, '\n'); cin.get();
                    continue;
                }
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 12 & 13 - ENGINE KASIR NOTA KEUANGAN");
                double totalBelanja;
                cout << " Masukkan Nominal Total Belanja Konsumen: Rp ";
                UIEngine::amankanInputDouble(totalBelanja);
                
                double pajak = totalBelanja * 0.10; // Pajak PB1 Mixue 10%
                double grandTotal = totalBelanja + pajak;
                cout << " Total Tagihan Netto (+ Pajak 10%)     : Rp " << grandTotal << "\n";
                
                double uangBayar;
                cout << " Masukkan Jumlah Uang Tunai Diterima   : Rp ";
                UIEngine::amankanInputDouble(uangBayar);
                
                if (uangBayar >= grandTotal) {
                    double kembalian = uangBayar - grandTotal;
                    cout << " Jumlah Uang Kembalian Pelanggan       : Rp " << kembalian << "\n";
                    shiftAktif.uangFisikAkhir += grandTotal;
                    
                    // Fitur 13: Cetak Struk dan Jurnal Pengeluaran otomatis ke berkas teks
                    ofstream struk("laporan_keuangan.txt", ios::app);
                    struk << "[TRANSAKSI] Shift:" << shiftAktif.idShift << " | Cash In: Rp " << grandTotal << "\n";
                    struk.close();
                    
                    // Update jam kerja kasir otomatis
                    for (size_t i = 0; i < engine.databaseHR.size(); ++i) {
                        if (engine.databaseHR[i].username == loggedInUser) {
                            engine.databaseHR[i].totalJamKerja += 2; // Menambah akumulasi jam kerja shift
                            engine.simpanGajiKeFile();
                            break;
                        }
                    }
                    UIEngine::tampilkanPesanSistem("Struk Dicetak! File log keuangan disinkronisasikan.", true);
                } else {
                    UIEngine::tampilkanPesanSistem("Transaksi Ditolak! Nominal pembayaran uang kurang.", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 4) {
                if (shiftAktif.isClosed) {
                    UIEngine::tampilkanPesanSistem("Sesi shift memang belum dibuka.", false);
                } else {
                    shiftAktif.isClosed = true;
                    engine.historiShift.push_back(shiftAktif);
                    UIEngine::tampilkanPesanSistem("Shift " + shiftAktif.idShift + " Ditutup. Rekap saldo diserahkan ke Admin.", true);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 5);
    }
};

// -------------------------------------------------------------------------
// Sub-Class 3: STAF GUDANG WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class GudangInterface : public WorkspaceInterface {
public:
    GudangInterface(string username)
        : WorkspaceInterface(username, GUDANG)
    {
    }
    
    void tampilkanMenuUtama(CoreDataEngine& engine) override {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("WORKSPACE LOGISTIK - MANAJEMEN GUDANG");
            cout << " [1] Monitor Detail Stok Es Krim & Komponen Pendukung\n"
                 << " [2] Input Penerimaan Barang Masuk & Restock Supplier\n"
                 << " [3] Searching & Sorting Data Stok Bahan Multilevel\n"
                 << " [4] Logout / Selesai Tugas\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-4): ";
            UIEngine::amankanInputInteger(pilihan);

            if (pilihan == 1) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 5, 6, 7 - DETAIL MONITORING REKAP STOK SPLIT LOGIC");
                cout << " Kategori     ID     Nama Komponen           Stok Di Gudang   Atribut Kondisi\n";
                cout << "------------------------------------------------------------------------\n";
                for (size_t i = 0; i < engine.inventorisGudang.size(); ++i) {
                    string tagKategori = (engine.inventorisGudang[i].kategori == 1) ? "[INTI]" : 
                                         (engine.inventorisGudang[i].kategori == 2) ? "[TOPPING]" : "[PENDUKUNG]";
                    cout << " " << left << setw(12) << tagKategori
                         << setw(6) << engine.inventorisGudang[i].idBahan
                         << setw(24) << engine.inventorisGudang[i].namaBahan
                         << right << setw(10) << engine.inventorisGudang[i].stokTersedia << " "
                         << left << setw(6) << engine.inventorisGudang[i].satuan
                         << " " << engine.inventorisGudang[i].spesifikasiKhusus << "\n";
                }
                cout << "\n Tekan ENTER untuk kembali...";
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 2) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 8 - SURAT PENERIMAAN BARANG LOGISTIK SUPPLIER");
                SupplierRecord suplai;
                cout << " Masukkan ID Dokumen Penerimaan: SPL-"; cin >> suplai.idSupplier;
                cout << " Masukkan Nama Vendor Supplier : "; cin >> suplai.namaSupplier;
                cout << " Masukkan ID Bahan Baku Suplai : "; cin >> suplai.idBahanSuplai;
                cout << " Masukkan Kuantitas Masuk      : "; UIEngine::amankanInputDouble(suplai.jumlahSuplai);
                cout << " Masukkan Tanggal Kirim        : "; cin >> suplai.tanggalRestock;

                // Proses penambahan stok real-time di sistem gudang
                bool found = false;
                for (size_t i = 0; i < engine.inventorisGudang.size(); ++i) {
                    if (engine.inventorisGudang[i].idBahan == suplai.idBahanSuplai) {
                        engine.inventorisGudang[i].stokTersedia += suplai.jumlahSuplai;
                        found = true;
                        break;
                    }
                }
                if (found) {
                    engine.dataSupplier.push_back(suplai);
                    engine.simpanStokKeFile();
                    UIEngine::tampilkanPesanSistem("Stok komponen berhasil ditambah berdasarkan dokumen suplai vendor!", true);
                } else {
                    UIEngine::tampilkanPesanSistem("Gagal! Kode ID komponen bahan baku tidak dikenali sistem.", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 3) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 14 - ADVANCE SEARCHING & MULTILEVEL SORTING");
                cout << " [1] Urutkan (Sorting) Komponen Berdasarkan Sisa Stok Terendah\n"
                     << " [2] Cari (Searching) Detail Komponen Berdasarkan ID Bahan\n"
                     << " Pilih Langkah Operasi (1-2): ";
                int subPil; UIEngine::amankanInputInteger(subPil);
                
                if (subPil == 1) {
                    // Bubble Sort Multilevel
                    for (size_t i = 0; i < engine.inventorisGudang.size() - 1; ++i) {
                        for (size_t j = 0; j < engine.inventorisGudang.size() - i - 1; ++j) {
                            if (engine.inventorisGudang[j].stokTersedia > engine.inventorisGudang[j+1].stokTersedia) {
                                swap(engine.inventorisGudang[j], engine.inventorisGudang[j+1]);
                            }
                        }
                    }
                    UIEngine::tampilkanPesanSistem("Data Terurut! Silakan cek kembali di Menu Monitor Detail Stok.", true);
                } else if (subPil == 2) {
                    string query; cout << " Masukkan ID Bahan Baku yang dicari: "; cin >> query;
                    bool found = false;
                    for (size_t i = 0; i < engine.inventorisGudang.size(); ++i) {
                        if (engine.inventorisGudang[i].idBahan == query) {
                            cout << " [KETEMU] Bahan: " << engine.inventorisGudang[i].namaBahan 
                                 << " | Sisa Stok: " << engine.inventorisGudang[i].stokTersedia << "\n";
                            found = true; break;
                        }
                    }
                    if(!found) UIEngine::tampilkanPesanSistem("Data Komponen Tidak Ditemukan!", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 4);
    }
};

// -------------------------------------------------------------------------
// Sub-Class 4: PORTAL CUSTOMER WORKSPACE INTERFACE
// -------------------------------------------------------------------------
class CustomerInterface : public WorkspaceInterface {
private:
    KeranjangNode* headKeranjang;
    OrderMode modeLayanan;
public:
	CustomerInterface(string username)
    : WorkspaceInterface(username, CUSTOMER),
      headKeranjang(NULL)
{
    modeLayanan = OFFLINE;
}

    ~CustomerInterface() {
        while (headKeranjang != NULL) {
            KeranjangNode* temp = headKeranjang;
            headKeranjang = headKeranjang->next;
            delete temp;
        }
    }

    void tambahKeKeranjangManual(string menu, int qty, double harga) {
        KeranjangNode* nodeBaru = new KeranjangNode(menu, qty, qty * harga);
        if (headKeranjang == NULL) {
            headKeranjang = nodeBaru;
        } else {
            KeranjangNode* temp = headKeranjang;
            while (temp->next != NULL) temp = temp->next;
            temp->next = nodeBaru;
        }
    }

    void tampilkanMenuUtama(CoreDataEngine& engine) override {
        int pilihan;
        do {
            UIEngine::bersihkanLayar();
            UIEngine::cetakHeader("PORTAL BELANJA MANDIRI KONSUMEN - MIXUE GIWANGAN");
            cout << " [1] Pilih Penyesuaian Mode Order Layanan (Online / Offline)\n"
                 << " [2] Jelajahi Katalog Menu Dinamis & Masukkan Order\n"
                 << " [3] Buka Sesi Keranjang Belanja Pelanggan (Linked List)\n"
                 << " [4] Kirim Queue Orderan Ke Kasir & Keluar Portal\n"
                 << "------------------------------------------------------------------------\n"
                 << " Masukkan Opsi Menu Pilihan (1-4): ";
            UIEngine::amankanInputInteger(pilihan);

            if (pilihan == 1) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 9 - PILIHAN MODE ORDER LAYANAN LOGIC");
                cout << " [1] Dine-In / Antrean Offline Take-Away\n"
                     << " [2] Online Delivery Servicing (+ Biaya Pengantaran Paket)\n"
                     << " Pilih Opsi Konfigurasi (1-2): ";
                int sub; UIEngine::amankanInputInteger(sub);
                modeLayanan = (sub == 2) ? ONLINE : OFFLINE;
                UIEngine::tampilkanPesanSistem("Konfigurasi Mode Pengiriman Berhasil Diperbarui!", true);
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 2) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 10 - KATALOG MENU DINAMIS INTEGRASI STOK OTOMATIS");
                cout << " -> DAFTAR PRODUK YANG TERSEDIA DI SISTEM GUDANG:\n";
                cout << " [1] Mixue_Oreo_Sundae  - Rp 16.000,00\n"
                     << " [2] Ice_Cream_Cone     - Rp  8.000,00\n"
                     << " Pilih Item Menu (1-2): ";
                int item; UIEngine::amankanInputInteger(item);
                cout << " Masukkan Kuantitas Porsi: ";
                int qty; UIEngine::amankanInputInteger(qty);

                // Validasi dan Fitur 10: Integrasi Pengurangan Stok Bahan Otomatis dari file resep
                bool stokAman = false;
                if (item == 1) {
                    // Cari Susu Cair (B01) dan Oreo (T01) di gudang
                    if (engine.inventorisGudang.size() >= 2) {
                        if (engine.inventorisGudang[0].stokTersedia >= (200 * qty) && engine.inventorisGudang[1].stokTersedia >= (30 * qty)) {
                            engine.inventorisGudang[0].stokTersedia -= (200 * qty); // Kurangi stok es krim
                            engine.inventorisGudang[1].stokTersedia -= (30 * qty);  // Kurangi topping oreo
                            tambahKeKeranjangManual("Mixue_Oreo_Sundae", qty, 16000.0);
                            stokAman = true;
                        }
                    }
                } else if (item == 2) {
                    if (engine.inventorisGudang.size() >= 1) {
                        if (engine.inventorisGudang[0].stokTersedia >= (150 * qty)) {
                            engine.inventorisGudang[0].stokTersedia -= (150 * qty);
                            tambahKeKeranjangManual("Ice_Cream_Cone", qty, 8000.0);
                            stokAman = true;
                        }
                    }
                }

                if (stokAman) {
                    engine.simpanStokKeFile();
                    UIEngine::tampilkanPesanSistem("Item berhasil masuk ke dalam daftar keranjang belanja Anda!", true);
                } else {
                    UIEngine::tampilkanPesanSistem("Transaksi Gagal! Komponen sediaan bahan baku di gudang menipis.", false);
                }
                cin.ignore(10000, '\n'); cin.get();
            }
            else if (pilihan == 3) {
                UIEngine::bersihkanLayar();
                UIEngine::cetakHeader("FITUR 11 - DAFTAR ANTREAN KERANJANG BELANJA LINKED LIST");
                if (headKeranjang == NULL) {
                    cout << " [!] Keranjang belanja Anda masih kosong.\n";
                } else {
                    KeranjangNode* temp = headKeranjang;
                    double akumulasi = 0.0;
                    while (temp != NULL) {
                        cout << " -> " << left << setw(22) << temp->namaMenu 
                             << " x " << setw(5) << temp->kuantitas 
                             << " Subtotal: Rp " << temp->subTotal << "\n";
                        akumulasi += temp->subTotal;
                        temp = temp->next;
                    }
                    if (modeLayanan == ONLINE) {
                        double delivery = 5000.0; // Tambahan Flat Service Charge Kurir Online
                        cout << " -> Biaya Ekspedisi Pengiriman Online: Rp " << delivery << "\n";
                        akumulasi += delivery;
                    }
                    cout << "------------------------------------------------------------------------\n";
                    cout << " TOTAL ESTIMASI TAGIHAN ANDA           : Rp " << akumulasi << "\n";
                }
                cout << "\n Tekan ENTER untuk melanjutkan...";
                cin.ignore(10000, '\n'); cin.get();
            }
        } while (pilihan != 4);
    }
};

// =========================================================================
// 5. SYSTEM CORE RUNTIME DRIVER (MAIN RUNTIME ENGINE)
// =========================================================================

int main() {
    CoreDataEngine coreEngine;
    
    coreEngine.sinkronisasiMultiFile();
    coreEngine.loadMenu();
    coreEngine.loadAkun();
    cout << "Jumlah akun : " << coreEngine.daftarAkun.size() << endl;

		for(size_t i=0;i<coreEngine.daftarAkun.size();i++)
		{
		    cout << coreEngine.daftarAkun[i].username
		         << " "
		         << coreEngine.daftarAkun[i].password
		         << " "
		         << coreEngine.daftarAkun[i].role
		         << endl;
		}
		
		system("pause");
    // Inisialisasi awal database relasional terintegrasi multi-file

    int menuUtamaAkses;
    do {
        UIEngine::bersihkanLayar();
        UIEngine::cetakHeader("SISTEM PORTAL AKUN UTAMA TERMINAL OPERASIONAL");
        cout << " Silakan tentukan hak akses penugasan Anda hari ini:\n"
             << " [1] Masuk Sebagai Administrator Utama \n"
             << " [2] Masuk Kredensial Meja Operasional Staf Kasir\n"
             << " [3] Masuk Penugasan Manajemen Logistik Staf Gudang\n"
             << " [4] Buka Akses Portal Layanan Mandiri Pelanggan (Customer)\n"
             << " [5] Shut Down / Matikan Daya Terminal Sistem Enterprise\n"
             << "------------------------------------------------------------------------\n"
             << " Pilih Akses Autentikasi (1-5): ";
        UIEngine::amankanInputInteger(menuUtamaAkses);

        WorkspaceInterface* ruangKerjaAktif = NULL;
        string username;
		string password;

		Akun loginAktif;

        switch (menuUtamaAkses) {
            case 1:
				cout<<"Username : ";
				cin>>username;
				cout<<"Password : ";
				cin>>password;
				if(coreEngine.login(username,password,loginAktif))
    			{
        		if(loginAktif.role==ADMIN)
       			 {
           		 ruangKerjaAktif=new AdminInterface(username);
       			 }
       			 else
       			 {
            	cout<<"Bukan akun Admin"<<endl;
           		 system("pause");
       			 }
   				 }
   				 else
   				 {
      			  cout<<"Login gagal"<<endl;
       				 system("pause");
   				 }
				break;
            case 2:
                cout<<"Username : ";
				cin>>username;
				cout<<"Password : ";
				cin>>password;
				if(coreEngine.login(username,password,loginAktif))
    			{
       			if(loginAktif.role==KASIR)
        		{
        		ruangKerjaAktif=new KasirInterface(username);
        		}
        		else
        		{
            	cout<<"Bukan akun Kasir"<<endl;
            	system("pause");
       			 }
    			}
    			else
    			{
        		cout<<"Login gagal"<<endl;
        		system("pause");
    			}
                break;
            case 3:
                cout<<"Username : ";
			    cin>>username;
			
			    cout<<"Password : ";
			    cin>>password;
			
			    if(coreEngine.login(username,password,loginAktif))
			    {
			        if(loginAktif.role==GUDANG)
			        {
			            ruangKerjaAktif=new GudangInterface(username);
			        }
			        else
			        {
			            cout<<"Bukan akun Gudang"<<endl;
			            system("pause");
			        }
			    }
			    else
			    {
			        cout<<"Login gagal"<<endl;
			        system("pause");
			    }
			
				break;
            case 4:
                ruangKerjaAktif = new CustomerInterface("Pelanggan_Mixue");
                break;
            case 5:
                UIEngine::bersihkanLayar();
                cout << "\n [*] Menutup interaksi berkas database .txt... Sukses.";
                cout << "\n [*] Seluruh status data aman. Sistem mati.\n\n";
                break;
            default:
                UIEngine::tampilkanPesanSistem("Pilihan tidak terdaftar di sistem security operasional.", false);
                cin.ignore(10000, '\n'); cin.get();
                break;
        }

        // Eksekusi Polimorfisme Workspace Kerja Aktif
        if (ruangKerjaAktif != NULL) {
            ruangKerjaAktif->tampilkanMenuUtama(coreEngine);
            delete ruangKerjaAktif; // Bersihkan memori pointer dari memori RAM heap
            ruangKerjaAktif = NULL;
        }

    } while (menuUtamaAkses != 5);



    return 0;
}

