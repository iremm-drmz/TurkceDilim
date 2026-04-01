#pragma once
#include <string>

enum class TokenType {
    // Anahtar Kelimeler (Keywords)
    YAZDIR,     // yazdir
    SAYI,       // sayi (değişken tanımı)
    EGER,       // eger
    YOKSA,      // yoksa
    DONGU,      // dongu
    FONKSIYON,  // fonksiyon (V2)
    DONDUR,     // dondur (V2)
    LISTE,      // liste (V3 - Dizi tanımlama için)
    SINIF,      // sinif (V3 - Nesne Yönelimli Programlama / OOP)
    YENI,       // yeni (V3 - Referans sınıf veya nesne yaratma - New)
    DENE,       // dene (V3 - Try)
    HATA_YAKALA,// hataYakala (V3 - Catch)
    
    // Veri Tipleri ve İsimlendirmeler
    KIMLIK,     // identifier (değişken isimleri, x, y vb.)
    RAKAM,      // number (123 vb.)
    METIN,      // string ("merhaba" vb.)
    
    // Operatörler ve Semboller
    ESIT,       // =
    ARTI,       // +
    EKSI,       // -
    CARPI,      // *
    BOLU,       // /
    NOKTA,      // . (V3: Sınıf üyelerine erişim için örn: araba.hiz)
    SOL_PARANTEZ,  // (
    SAG_PARANTEZ,  // )
    SOL_KUMELI,    // {
    SAG_KUMELI,    // }
    SOL_DIZI,      // [ (V3: Array/Liste Başlangıcı)
    SAG_DIZI,      // ] (V3: Array/Liste Bitişi)
    NOKTALI_VIRGUL,// ;
    VIRGUL,        // , (V2: Fonksiyon parametreleri için)
    VE_ISARETI,    // & (V2: Pointer bellek adresleme işlemleri için)
    
    // Dosya Sonu / Satır Sonu
    YENI_SATIR, // \n (noktalı virgül yerine geçecek)
    DOSYA_SONU,
    
    // TanımsızKarakter (Hata Durumu)
    GECERSIZ
};

struct Token {
    TokenType tur; // type
    std::string deger; // literal
};
