#include "Lexer.h"
#include <unordered_map>
#include <cctype>

Lexer::Lexer(const std::string& girdi) : girdi(girdi), mevcutKonum(0), okumaKonumu(0), karakter(0) {
    karakterOku(); // ilk karakteri oku ve başla
}

void Lexer::karakterOku() {
    if (okumaKonumu >= girdi.length()) {
        karakter = 0; // NULL, yani dosya sonu
    } else {
        karakter = girdi[okumaKonumu];
    }
    mevcutKonum = okumaKonumu;
    okumaKonumu++;
}

char Lexer::sonrakiKaraktereBak() {
    if (okumaKonumu >= girdi.length()) {
        return 0;
    } else {
        return girdi[okumaKonumu];
    }
}

void Lexer::bosluklariGec() {
    // Sadece boşluk ve tabları geç. '\n' karakterlerini atlamıyoruz çünkü noktalı virgül yerine satır sonunu kullanacağız.
    while (karakter == ' ' || karakter == '\t' || karakter == '\r') {
        karakterOku();
    }
}

TokenType Lexer::anahtarKelimeMi(const std::string& kimlik) {
    // Türkçe anahtar kelimelerimiz
    static std::unordered_map<std::string, TokenType> anahtarKelimeler = {
        {"yazdir", TokenType::YAZDIR},
        {"sayi", TokenType::SAYI},
        {"eger", TokenType::EGER},
        {"yoksa", TokenType::YOKSA},
        {"dongu", TokenType::DONGU},
        {"fonksiyon", TokenType::FONKSIYON}, // V2
        {"dondur", TokenType::DONDUR},       // V2
        {"liste", TokenType::LISTE},         // V3
        {"sinif", TokenType::SINIF},         // V3 OOP
        {"yeni", TokenType::YENI},           // V3 OOP Obj Yaratimi
        {"dene", TokenType::DENE},           // V3 Try-Catch
        {"hataYakala", TokenType::HATA_YAKALA} // V3 Try-Catch
    };

    auto iter = anahtarKelimeler.find(kimlik);
    if (iter != anahtarKelimeler.end()) {
        return iter->second; // anahtar kelime bulundu
    }
    return TokenType::KIMLIK; // özel bir fonksiyon değilse, kullanıcı kendi değişkeni tanımlamıştır
}

std::string Lexer::kimlikOku() {
    size_t baslangic = mevcutKonum;
    // Harf veya altçizgi olduğu sürece oku (değişken isimlerinde geçerli olanlar)
    while (std::isalpha(karakter) || karakter == '_') {
        karakterOku();
    }
    return girdi.substr(baslangic, mevcutKonum - baslangic);
}

std::string Lexer::rakamOku() {
    size_t baslangic = mevcutKonum;
    while (std::isdigit(karakter)) {
        karakterOku();
    }
    return girdi.substr(baslangic, mevcutKonum - baslangic);
}

std::string Lexer::metinOku() {
    karakterOku(); // İlk tırnağı atla (" atlanır)
    size_t baslangic = mevcutKonum;
    while (karakter != '"' && karakter != 0) {
        karakterOku();
    }
    std::string metin = girdi.substr(baslangic, mevcutKonum - baslangic);
    karakterOku(); // Kapanış tırnağını atla (" atlanır)
    return metin;
}

Token Lexer::siradakiToken() {
    Token tok;
    bosluklariGec();

    switch (karakter) {
        case '=': tok = {TokenType::ESIT, "="}; break;
        case '+': tok = {TokenType::ARTI, "+"}; break;
        case '-': tok = {TokenType::EKSI, "-"}; break;
        case '*': tok = {TokenType::CARPI, "*"}; break;
        case '/': tok = {TokenType::BOLU, "/"}; break;
        case '(': tok = {TokenType::SOL_PARANTEZ, "("}; break;
        case ')': tok = {TokenType::SAG_PARANTEZ, ")"}; break;
        case '{': tok = {TokenType::SOL_KUMELI, "{"}; break;
        case '}': tok = {TokenType::SAG_KUMELI, "}"}; break;
        case '[': tok = {TokenType::SOL_DIZI, "["}; break; // V3 Liste
        case ']': tok = {TokenType::SAG_DIZI, "]"}; break; // V3 Liste
        case ';': tok = {TokenType::NOKTALI_VIRGUL, ";"}; break;
        case ',': tok = {TokenType::VIRGUL, ","}; break; // V2 Fonksiyon par.
        case '&': tok = {TokenType::VE_ISARETI, "&"}; break; // V2 Bellek adresi
        case '.': tok = {TokenType::NOKTA, "."}; break; // V3 Sınıf Üyesi Erişim
        case '\n': tok = {TokenType::YENI_SATIR, "\\n"}; break; // Enter karakteri
        case '"': 
            tok.deger = metinOku();
            tok.tur = TokenType::METIN;
            return tok; // metinOku zaten ilerleteceği için beklemeden döneriz
        case 0: tok = {TokenType::DOSYA_SONU, ""}; break;
        default:
            if (std::isalpha(karakter) || karakter == '_') {
                tok.deger = kimlikOku();
                tok.tur = anahtarKelimeMi(tok.deger);
                return tok; // kimlikOku zaten ilerletir
            } else if (std::isdigit(karakter)) {
                tok.deger = rakamOku();
                tok.tur = TokenType::RAKAM;
                return tok; // rakamOku zaten ilerletir
            } else {
                tok = {TokenType::GECERSIZ, std::string(1, karakter)};
            }
            break;
    }

    karakterOku();
    return tok;
}

std::vector<Token> Lexer::tokenlereAyir() {
    std::vector<Token> kelimeler;
    Token tok = siradakiToken();
    while (tok.tur != TokenType::DOSYA_SONU) {
        kelimeler.push_back(tok);
        tok = siradakiToken();
    }
    kelimeler.push_back({TokenType::DOSYA_SONU, "EOF"});
    return kelimeler;
}
