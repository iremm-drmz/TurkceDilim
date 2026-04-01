#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Token.h"

// Soyut Sözdizimi Ağacı (Abstract Syntax Tree - AST) Düğüm Tipleri
enum class ASTTip {
    PROGRAM,
    DEGISKEN_TANIMLAMA, // örn: sayi yas = 20
    YAZDIRMA,           // örn: yazdir("merhaba")
    SAYI_DEGERI,        // örn: 5
    METIN_DEGERI,       // örn: "merhaba"
    KIMLIK_DEGERI,      // örn: x
    MATEMATIK_ISLEMI,   // örn: 5 + x * 2
    FONKSIYON_TANIMLAMA,// V2: fonksiyon topla() {}
    FONKSIYON_CAGIRMA,  // V2: topla(5, 10)
    DONDURME,           // V2: dondur sonuc
    ISARETCI_ADRES,     // V2: &x (bellekteki adresi alma)
    DEGISKEN_ATAMA,     // V2: mevcut degiskeni guncelleme (örn: yas = 25) 
    LISTE_DEGERI,       // V3: [10, 20, "selam"] (Array)
    DENE_YAKALA,        // V3: dene - hataYakala 
    SINIF_TANIMLAMA,    // V3: sinif Araba {}
    NESNE_YARATMA,      // V3: yeni Araba()
    NESNE_ERISIMI       // V3: araba.hiz
};

// Ağaçtaki temel düğüm
struct ASTNode {
    ASTTip tip;
    ASTNode(ASTTip t) : tip(t) {}
    virtual ~ASTNode() = default; 
};

// Ağacın kökü (Tüm programı temsil eder)
struct ProgramNode : public ASTNode {
    std::vector<std::unique_ptr<ASTNode>> ifadeler;
    ProgramNode() : ASTNode(ASTTip::PROGRAM) {}
};

struct SayiNode : public ASTNode {
    std::string deger;
    SayiNode(const std::string& d) : ASTNode(ASTTip::SAYI_DEGERI), deger(d) {}
};

struct MetinNode : public ASTNode {
    std::string deger;
    MetinNode(const std::string& d) : ASTNode(ASTTip::METIN_DEGERI), deger(d) {}
};

struct KimlikNode : public ASTNode {
    std::string isim;
    // V3: Liste İndeksi `[0]` kısmı için eklenti
    std::unique_ptr<ASTNode> indeksDegeri; // Null olabilir, doluysa Array Access'tir (örn: yas[2])

    KimlikNode(const std::string& i) : ASTNode(ASTTip::KIMLIK_DEGERI), isim(i), indeksDegeri(nullptr) {}
};

// V3 - Çoklu Değerleri Tutan Node
struct ListeNode : public ASTNode {
    std::vector<std::unique_ptr<ASTNode>> elemanlar;
    ListeNode(std::vector<std::unique_ptr<ASTNode>> d) : ASTNode(ASTTip::LISTE_DEGERI), elemanlar(std::move(d)) {}
};

struct MatematikNode : public ASTNode {
    std::unique_ptr<ASTNode> sol;
    std::unique_ptr<ASTNode> sag;
    TokenType islemOp;
    MatematikNode(std::unique_ptr<ASTNode> s, TokenType op, std::unique_ptr<ASTNode> sg)
        : ASTNode(ASTTip::MATEMATIK_ISLEMI), sol(std::move(s)), islemOp(op), sag(std::move(sg)) {}
};

struct DegiskenTanimlamaNode : public ASTNode {
    std::string degiskenIsmi;
    std::unique_ptr<ASTNode> atananDeger;
    DegiskenTanimlamaNode(const std::string& dIsim, std::unique_ptr<ASTNode> deger) 
        : ASTNode(ASTTip::DEGISKEN_TANIMLAMA), degiskenIsmi(dIsim), atananDeger(std::move(deger)) {}
};

struct YazdirmaNode : public ASTNode {
    std::unique_ptr<ASTNode> yazdirilacakIfade;
    YazdirmaNode(std::unique_ptr<ASTNode> ifade) 
        : ASTNode(ASTTip::YAZDIRMA), yazdirilacakIfade(std::move(ifade)) {}
};

// V2 - Fonksiyon Node Tanımları
struct DondurNode : public ASTNode {
    std::unique_ptr<ASTNode> dondurulecekIfade;
    DondurNode(std::unique_ptr<ASTNode> ifade) : ASTNode(ASTTip::DONDURME), dondurulecekIfade(std::move(ifade)) {}
};

struct FonksiyonTanimlamaNode : public ASTNode {
    std::string fonksiyonIsmi;
    std::vector<std::string> parametreler;
    std::vector<std::unique_ptr<ASTNode>> govde;
    FonksiyonTanimlamaNode(const std::string& isim, std::vector<std::string> param, std::vector<std::unique_ptr<ASTNode>> g)
        : ASTNode(ASTTip::FONKSIYON_TANIMLAMA), fonksiyonIsmi(isim), parametreler(std::move(param)), govde(std::move(g)) {}
};

struct FonksiyonCagirmaNode : public ASTNode {
    std::string fonksiyonIsmi;
    std::vector<std::unique_ptr<ASTNode>> argumanlar;
    FonksiyonCagirmaNode(const std::string& isim, std::vector<std::unique_ptr<ASTNode>> arg)
        : ASTNode(ASTTip::FONKSIYON_CAGIRMA), fonksiyonIsmi(isim), argumanlar(std::move(arg)) {}
};

// V2 - İşaretçi (Pointer) RAM Mimarisi / Referans
struct IsaretciAdresNode : public ASTNode {
    std::string degiskenIsmi;
    IsaretciAdresNode(const std::string& isim) : ASTNode(ASTTip::ISARETCI_ADRES), degiskenIsmi(isim) {}
};

// V2 - Atama (Varolan değişkeni güncelleştirme - x = 10)
struct DegiskenAtamaNode : public ASTNode {
    std::string degiskenIsmi;
    std::unique_ptr<ASTNode> atananDeger;
    DegiskenAtamaNode(const std::string& dIsim, std::unique_ptr<ASTNode> deger) 
        : ASTNode(ASTTip::DEGISKEN_ATAMA), degiskenIsmi(dIsim), atananDeger(std::move(deger)) {}
};

// V3 - Dene-Yakala (Try Catch Blokları)
struct DeneYakalaNode : public ASTNode {
    std::vector<std::unique_ptr<ASTNode>> deneGovde;
    std::string hataMesajiDegiskenIsmi;
    std::vector<std::unique_ptr<ASTNode>> yakalaGovde;
    
    DeneYakalaNode(std::vector<std::unique_ptr<ASTNode>> degov, const std::string& hata, std::vector<std::unique_ptr<ASTNode>> yagov)
        : ASTNode(ASTTip::DENE_YAKALA), deneGovde(std::move(degov)), hataMesajiDegiskenIsmi(hata), yakalaGovde(std::move(yagov)) {}
};

// V3 - Sınıf (OOP - Object Oriented) Node'ları
struct SinifTanimlamaNode : public ASTNode {
    std::string sinifIsmi;
    std::vector<std::unique_ptr<ASTNode>> govde; // Sınıfın içindeki fonksiyonlar/değişkenler
    SinifTanimlamaNode(const std::string& isim, std::vector<std::unique_ptr<ASTNode>> g)
        : ASTNode(ASTTip::SINIF_TANIMLAMA), sinifIsmi(isim), govde(std::move(g)) {}
};

struct NesneYaratmaNode : public ASTNode { // kisi = yeni Kisi()
    std::string sinifIsmi;
    NesneYaratmaNode(const std::string& isim) : ASTNode(ASTTip::NESNE_YARATMA), sinifIsmi(isim) {}
};

struct NesneErisimNode : public ASTNode { // kisi.yas veya araba.hiz
    std::unique_ptr<ASTNode> nesneIfadesi; // kisi olan kısım
    std::string ozellikIsmi; // yas veya hiz olan kısım
    NesneErisimNode(std::unique_ptr<ASTNode> nesIfade, const std::string& ozIsmi)
        : ASTNode(ASTTip::NESNE_ERISIMI), nesneIfadesi(std::move(nesIfade)), ozellikIsmi(ozIsmi) {}
};
