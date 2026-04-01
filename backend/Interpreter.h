#pragma once
#include <unordered_map>
#include <string>
#include <memory>
#include <vector>
#include "AST.h"

// Fonksiyonlardan "return / dondur" komutunu çıkabilmesi için C++ Exception Mimarisi
struct ReturnException {
    std::string deger;
};

// Ağacı (AST) gezip komutları hesaplayan donanım
class Interpreter {
public:
    Interpreter() = default;
    void calistir(const std::unique_ptr<ProgramNode>& program);

private:
    // Değişken RAM'i (Local Scope & Global Scope Birleşimi için Call Stack Mantığı)
    std::vector<std::unordered_map<std::string, std::string>> bellekStack = {{}}; // Başlangıçta 1 Global Memory

    // Hafızada tanımlanan V2 Fonksiyonları
    std::unordered_map<std::string, FonksiyonTanimlamaNode*> fonksiyonlar;
    
    // V3 Objeler/Sınıflar (OOP) için Memory Registry
    std::unordered_map<std::string, SinifTanimlamaNode*> sinifTanimlari;

    void komutCalistir(ASTNode* node);
    
    void degiskenTanimla(DegiskenTanimlamaNode* node);
    void degiskenAtama(DegiskenAtamaNode* node); // V2 Atama 
    void yazdir(YazdirmaNode* node);
    void fonksiyonTanimla(FonksiyonTanimlamaNode* node);
    void sinifTanimla(SinifTanimlamaNode* node); // V3
    void deneYakalaYurut(DeneYakalaNode* node);  // V3
    
    std::string ifadeDegeriniAl(ASTNode* node);
    std::string matematikIslemiHesapla(MatematikNode* node);
    std::string fonksiyonCagir(FonksiyonCagirmaNode* node);
    std::string bellekAdresiCoz(IsaretciAdresNode* node);
    std::string nesneYarat(NesneYaratmaNode* node); // V3: yeni Class() çağrıldığında
    std::string nesneErisimIslet(NesneErisimNode* node); // V3: obj.variable çağrıldığında

    // V2 Pointer & Memory Manager
    std::string bellekGetir(const std::string& kimlikIsmi);
    void bellekYaz(const std::string& kimlikIsmi, const std::string& deger);
};
