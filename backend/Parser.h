#pragma once
#include <vector>
#include <memory>
#include <stdexcept>
#include "Token.h"
#include "AST.h"

// Ayrılan kelimeleri (Token'ları) okuyup gramer kurallarımıza göre bir ağaç (AST) çıkaran sınıf.
class Parser {
public:
    Parser(const std::vector<Token>& tokenler);
    std::unique_ptr<ProgramNode> parse();

private:
    std::vector<Token> tokenler;
    size_t mevcutKonum;

    // Yardımcı (Cursor - İmleç) Metotları
    Token anlikToken();
    Token oncekiToken();
    Token siradakiToken();
    bool bittiMi();
    
    // Gramer Doğrulama
    Token tokenTuket(TokenType beklenenTip, const std::string& hataMesaji);
    void satirSonuTuket();
    
    // İşlem (Statement) Çözümleyicileri
    std::unique_ptr<ASTNode> komutCozumle();               
    std::unique_ptr<ASTNode> degiskenTanimlamaCozumle(); 
    std::unique_ptr<ASTNode> yazdirmaCozumle();          
    
    // V2: Fonksiyon ve Döndürme İşlemleri
    std::unique_ptr<ASTNode> fonksiyonTanimlamaCozumle(); 
    std::unique_ptr<ASTNode> dondurCozumle();
    
    // V3: Sınıf (OOP) ve Hata Yakalama İşlemleri
    std::unique_ptr<ASTNode> sinifTanimlamaCozumle();
    std::unique_ptr<ASTNode> deneYakalaCozumle();

    // İfade (Expression) Çözümleyicileri (Matematik & Fonksiyon Çağrısı)
    std::unique_ptr<ASTNode> ifadeCozumle();             
    std::unique_ptr<ASTNode> ikiliIslemToplamaCikarma(); 
    std::unique_ptr<ASTNode> ikiliIslemCarpmaBolme();    
    std::unique_ptr<ASTNode> temelDegerCozumle();        
};
