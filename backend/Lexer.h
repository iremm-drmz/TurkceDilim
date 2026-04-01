#pragma once
#include <string>
#include <vector>
#include "Token.h"

// Lexer (Sözcük Analizörü) sınıfımız. Metni alır ve kelimelere - operatörlere ayırır.
class Lexer {
public:
    Lexer(const std::string& girdi);
    std::vector<Token> tokenlereAyir();

private:
    std::string girdi;
    size_t mevcutKonum; // imlecin anlık konumu
    size_t okumaKonumu; // imlecin bir sonraki okuyacağı konum
    char karakter; // okunan anlık karakter (ch)

    void karakterOku();
    char sonrakiKaraktereBak();
    void bosluklariGec();
    
    Token siradakiToken();
    std::string kimlikOku(); // identifier oku (örneğin: deneme_degiskeni)
    std::string rakamOku(); // sayıları oku
    std::string metinOku(); // çift tırnak içindeki metinleri oku
    
    TokenType anahtarKelimeMi(const std::string& kimlik);
};
