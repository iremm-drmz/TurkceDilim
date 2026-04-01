#include "Interpreter.h"
#include <iostream>
#include <stdexcept>
#include <string>

// V2 - Gelişmiş Bellek Yönetimi (Memory Scope Management)
std::string Interpreter::bellekGetir(const std::string& kimlikIsmi) {
    // Call stack mantığı: Son (En içteki metod) scope'tan başla, bulamazsan geriye (Global'e) doğru git
    for (auto it = bellekStack.rbegin(); it != bellekStack.rend(); ++it) {
        if (it->find(kimlikIsmi) != it->end()) {
            std::string gercekMekan = it->at(kimlikIsmi);
            
            // Pointer Çözümleme (Eğer değer bir adres '#PTR:' taşıyorsa, asıl değeri recursive getir)
            if (gercekMekan.rfind("#PTR:", 0) == 0) {
                std::string adrestekiDegisken = gercekMekan.substr(5);
                return bellekGetir(adrestekiDegisken); // Hangi belleği gösteriyorsa oradakini al (örn: *x)
            }
            return gercekMekan;
        }
    }
    throw std::runtime_error("Tanimlanmamis degisken kullanildi: " + kimlikIsmi);
}

void Interpreter::bellekYaz(const std::string& kimlikIsmi, const std::string& deger) {
    // Değişken varsa üstüne yazdırırken pointer/referans olup olmadığını kontrol et (Advanced Pointer Logic)
    if (bellekStack.back().find(kimlikIsmi) != bellekStack.back().end()) {
        std::string mevcutDurum = bellekStack.back()[kimlikIsmi];
        
        if (mevcutDurum.rfind("#PTR:", 0) == 0) {
            std::string hedefPointer = mevcutDurum.substr(5);
            // hedef pointer'ın bağlı olduğu Orijinal RAM bölgesini bul ve update et
            for (auto it = bellekStack.rbegin(); it != bellekStack.rend(); ++it) {
                 if (it->find(hedefPointer) != it->end()) {
                     (*it)[hedefPointer] = deger;
                     return;
                 }
            }
        }
    }
    
    // Pointer değilse normal bir değişken ataması (En üstte yani current scope içinde)
    bellekStack.back()[kimlikIsmi] = deger;
}

void Interpreter::calistir(const std::unique_ptr<ProgramNode>& program) {
    if (!program) return;
    for (const auto& ifade : program->ifadeler) {
        komutCalistir(ifade.get());
    }
}

void Interpreter::komutCalistir(ASTNode* node) {
    if (!node) return;

    if (node->tip == ASTTip::DEGISKEN_TANIMLAMA) {
        degiskenTanimla(static_cast<DegiskenTanimlamaNode*>(node));
    } else if (node->tip == ASTTip::DEGISKEN_ATAMA) {
        degiskenAtama(static_cast<DegiskenAtamaNode*>(node));
    } else if (node->tip == ASTTip::YAZDIRMA) {
        yazdir(static_cast<YazdirmaNode*>(node));
    } else if (node->tip == ASTTip::FONKSIYON_TANIMLAMA) {
        fonksiyonTanimla(static_cast<FonksiyonTanimlamaNode*>(node));
    } else if (node->tip == ASTTip::DONDURME) {
        // Return (Döndür) komutu tetiklendiğinde C++ exception fırlatarak execution tree'si bypass edilir
        std::string deger = ifadeDegeriniAl(static_cast<DondurNode*>(node)->dondurulecekIfade.get());
        throw ReturnException{deger};
    } else if (node->tip == ASTTip::FONKSIYON_CAGIRMA) {
        fonksiyonCagir(static_cast<FonksiyonCagirmaNode*>(node));
    } else if (node->tip == ASTTip::SINIF_TANIMLAMA) {          // V3 
        sinifTanimla(static_cast<SinifTanimlamaNode*>(node));
    } else if (node->tip == ASTTip::DENE_YAKALA) {              // V3
        deneYakalaYurut(static_cast<DeneYakalaNode*>(node));
    } else {
        std::cerr << "Calistirilamayan komut tipi saptandi!" << std::endl;
    }
}

void Interpreter::fonksiyonTanimla(FonksiyonTanimlamaNode* node) {
    fonksiyonlar[node->fonksiyonIsmi] = node;
}

void Interpreter::sinifTanimla(SinifTanimlamaNode* node) {
    sinifTanimlari[node->sinifIsmi] = node;
}

void Interpreter::deneYakalaYurut(DeneYakalaNode* node) {
    try {
        // Dene bloğunu yürüt
        std::unordered_map<std::string, std::string> lokalBellek;
        bellekStack.push_back(lokalBellek);
        for (const auto& komut : node->deneGovde) {
            komutCalistir(komut.get());
        }
        bellekStack.pop_back();
    } catch (const std::runtime_error& err) {
        bellekStack.pop_back(); // Hata fırladığında block kapandı bellek temizle
        // Hata Yakala bloğuna geç ve hata mesajını içine göm (Örn: hataYakala(m) -> m'in içerisine göm)
        std::unordered_map<std::string, std::string> hataBellek;
        hataBellek[node->hataMesajiDegiskenIsmi] = err.what();
        bellekStack.push_back(hataBellek);
        for (const auto& komut : node->yakalaGovde) {
            komutCalistir(komut.get());
        }
        bellekStack.pop_back();
    }
}

void Interpreter::degiskenTanimla(DegiskenTanimlamaNode* node) {
    std::string deger = ifadeDegeriniAl(node->atananDeger.get());
    bellekYaz(node->degiskenIsmi, deger);
}

void Interpreter::degiskenAtama(DegiskenAtamaNode* node) {
    std::string deger = ifadeDegeriniAl(node->atananDeger.get());
    bellekYaz(node->degiskenIsmi, deger); // bellekteki pointer/değişken algoritmasını çalıştırıp üstüne var olan değere yazar
}

void Interpreter::yazdir(YazdirmaNode* node) {
    std::string ciktisi = ifadeDegeriniAl(node->yazdirilacakIfade.get());
    std::cout << ciktisi << std::endl;
}

std::string Interpreter::ifadeDegeriniAl(ASTNode* node) {
    if (!node) return "";

    if (node->tip == ASTTip::SAYI_DEGERI) {
        return static_cast<SayiNode*>(node)->deger;
    } else if (node->tip == ASTTip::METIN_DEGERI) {
        return static_cast<MetinNode*>(node)->deger;
    } else if (node->tip == ASTTip::KIMLIK_DEGERI) {
        std::string isim = static_cast<KimlikNode*>(node)->isim;
        std::string gercekDeger = bellekGetir(isim);
        
        // V3 Liste İndeks Kontrolü (Örn: notlar[1] isteniyorsa)
        auto knode = static_cast<KimlikNode*>(node);
        if (knode->indeksDegeri) {
            std::string indeksStr = ifadeDegeriniAl(knode->indeksDegeri.get());
            int indeksAranan = std::stoi(indeksStr);
            
            // gercekDeger "[10, 20, 30]" formatındadır, virgüllerle ayır
            if (gercekDeger.length() > 2 && gercekDeger.front() == '[' && gercekDeger.back() == ']') {
                std::string islenmis = gercekDeger.substr(1, gercekDeger.length() - 2);
                std::vector<std::string> parcalar;
                size_t pos = 0;
                while ((pos = islenmis.find(',')) != std::string::npos) {
                    parcalar.push_back(islenmis.substr(0, pos));
                    islenmis.erase(0, pos + 1);
                }
                parcalar.push_back(islenmis);
                
                if (indeksAranan >= 0 && indeksAranan < parcalar.size()) {
                    return parcalar[indeksAranan];
                } else {
                    throw std::runtime_error("Liste (dizi) sinirlarini asan bir indeks secildi: " + std::to_string(indeksAranan));
                }
            } else {
                throw std::runtime_error(isim + " degiskeni bir liste degil.");
            }
        }
        
        return gercekDeger; // Normal değişkense olduğu gibi döndür
    } else if (node->tip == ASTTip::MATEMATIK_ISLEMI) {
        return matematikIslemiHesapla(static_cast<MatematikNode*>(node));
    } else if (node->tip == ASTTip::ISARETCI_ADRES) {
        // V2: Bellek adresi isteği 'sayi ptr = &yas;' yaparsa
        return "#PTR:" + static_cast<IsaretciAdresNode*>(node)->degiskenIsmi;
    } else if (node->tip == ASTTip::FONKSIYON_CAGIRMA) {
        return fonksiyonCagir(static_cast<FonksiyonCagirmaNode*>(node));
    } else if (node->tip == ASTTip::NESNE_YARATMA) {
        return nesneYarat(static_cast<NesneYaratmaNode*>(node));
    } else if (node->tip == ASTTip::NESNE_ERISIMI) {
        return nesneErisimIslet(static_cast<NesneErisimNode*>(node));
    } else if (node->tip == ASTTip::LISTE_DEGERI) {
        // V3: Listeyi text'e (JSON Array stili) dönüştür
        auto lnode = static_cast<ListeNode*>(node);
        std::string sonuc = "[";
        for (size_t i = 0; i < lnode->elemanlar.size(); ++i) {
            sonuc += ifadeDegeriniAl(lnode->elemanlar[i].get());
            if (i < lnode->elemanlar.size() - 1) sonuc += ",";
        }
        sonuc += "]";
        return sonuc;
    }
    
    return "";
}

std::string Interpreter::matematikIslemiHesapla(MatematikNode* node) {
    if (!node) return "0";
    std::string solDegerStr = ifadeDegeriniAl(node->sol.get());
    std::string sagDegerStr = ifadeDegeriniAl(node->sag.get());

    try {
        double solDeger = std::stod(solDegerStr);
        double sagDeger = std::stod(sagDegerStr);
        double sonuc = 0;
        switch (node->islemOp) {
            case TokenType::ARTI: sonuc = solDeger + sagDeger; break;
            case TokenType::EKSI: sonuc = solDeger - sagDeger; break;
            case TokenType::CARPI: sonuc = solDeger * sagDeger; break;
            case TokenType::BOLU: 
                if (sagDeger == 0.0) throw std::runtime_error("HATA Sifira kalansiz bolme iptal edildi!");
                sonuc = solDeger / sagDeger; break;
            default: throw std::runtime_error("Hatali matematik operatoru.");
        }
        if (sonuc == static_cast<long long>(sonuc)) {
            return std::to_string(static_cast<long long>(sonuc));
        }
        return std::to_string(sonuc);
    } catch (...) {
        if (node->islemOp == TokenType::ARTI) {
            return solDegerStr + sagDegerStr; 
        }
        throw std::runtime_error("String ve sayilar / bilinmeyen degerler arasinda islem yapilamaz ('" + solDegerStr + "', '" + sagDegerStr + "').");
    }
}

std::string Interpreter::fonksiyonCagir(FonksiyonCagirmaNode* node) {
    if (node->fonksiyonIsmi == "rastgele") {
        if (node->argumanlar.size() != 2) throw std::runtime_error("rastgele(min, max) seklinde kullanilmali.");
        int min = std::stoi(ifadeDegeriniAl(node->argumanlar[0].get()));
        int max = std::stoi(ifadeDegeriniAl(node->argumanlar[1].get()));
        int rastgele = min + (rand() % (max - min + 1));
        return std::to_string(rastgele);
    } 
    if (node->fonksiyonIsmi == "uzunluk") {
        if (node->argumanlar.size() != 1) throw std::runtime_error("uzunluk(\"metin\") seklinde kullanilmali.");
        std::string deger = ifadeDegeriniAl(node->argumanlar[0].get());
        return std::to_string(deger.length());
    }

    if (fonksiyonlar.find(node->fonksiyonIsmi) == fonksiyonlar.end()) {
        // Obje Fonksiyonuysa kontrolü atla (örn: araba.calistir()) -> Parser nesneyi 0. parametre olarak gömdü
        if (node->argumanlar.size() > 0 && 
            node->argumanlar[0]->tip == ASTTip::KIMLIK_DEGERI && 
            bellekGetir(static_cast<KimlikNode*>(node->argumanlar[0].get())->isim).rfind("#OBJ:", 0) == 0) {
            
            std::string nesneReferansi = static_cast<KimlikNode*>(node->argumanlar[0].get())->isim;
            std::string sinifTuru = bellekGetir(nesneReferansi).substr(5); 

            // Araba sınıfını bul
            if (sinifTanimlari.find(sinifTuru) == sinifTanimlari.end()) throw std::runtime_error("Bulunamayan sinif objesi.");
            SinifTanimlamaNode* sTanim = sinifTanimlari[sinifTuru];
            
            // Sınıfın içindeki fonskiyonu ara (Örn: calistir())
            FonksiyonTanimlamaNode* hedefFonk = nullptr;
            for(auto& eleman : sTanim->govde) {
                if(eleman->tip == ASTTip::FONKSIYON_TANIMLAMA) {
                    auto fNode = static_cast<FonksiyonTanimlamaNode*>(eleman.get());
                    if(fNode->fonksiyonIsmi == node->fonksiyonIsmi) { hedefFonk = fNode; break; }
                }
            }
            if(!hedefFonk) throw std::runtime_error(sinifTuru + " objesi icinde '" + node->fonksiyonIsmi + "()' bulunamadi.");
            
            // Parametre sayısı eşleştirmesi (kendi 'this' nesnesi dahil +1 değil)
            if (hedefFonk->parametreler.size() != node->argumanlar.size() - 1) { // 1 eksiği çünkü gizli obje var
                throw std::runtime_error("'" + node->fonksiyonIsmi + "' fonksiyonu icin eksik arguman.");
            }
            
            // Sınıf metodu için ortam kur
            std::unordered_map<std::string, std::string> lokalBellek;
            // Class metodunun kendine has "this" (Nesnenin asıl konumu) parametreleri bellege gomer
            for (auto& parca : sTanim->govde) {
                if (parca->tip == ASTTip::DEGISKEN_TANIMLAMA) {
                    auto dNode = static_cast<DegiskenTanimlamaNode*>(parca.get());
                    // Orjinal Bellek değişken adı: nesneIsmi_degiskenIsmi -> lokal erişim adı: degiskenIsmi
                    std::string globalErisimAdi = nesneReferansi + "_" + dNode->degiskenIsmi;
                    try { lokalBellek[dNode->degiskenIsmi] = bellekGetir(globalErisimAdi); } 
                    catch (...) { lokalBellek[dNode->degiskenIsmi] = ifadeDegeriniAl(dNode->atananDeger.get()); }
                }
            }

            for (size_t i = 0; i < hedefFonk->parametreler.size(); ++i) {
                lokalBellek[hedefFonk->parametreler[i]] = ifadeDegeriniAl(node->argumanlar[i+1].get());
            }
            bellekStack.push_back(lokalBellek);
            std::string result = "";
            try {
                for (const auto& komut : hedefFonk->govde) { komutCalistir(komut.get()); }
            } catch (const ReturnException& retEx) { result = retEx.deger; }
            bellekStack.pop_back();
            return result;
        }

        throw std::runtime_error("Bilinmeyen fonksiyon: " + node->fonksiyonIsmi + "()");
    }
    
    FonksiyonTanimlamaNode* fonkTanim = fonksiyonlar[node->fonksiyonIsmi];
    if (fonkTanim->parametreler.size() != node->argumanlar.size()) {
        throw std::runtime_error("'" + node->fonksiyonIsmi + "' fonksiyonu icin yalnis eksik veya fazla arguman kullanildi.");
    }
    
    // Argümanların o anki değerlerini çöz
    std::vector<std::string> argumanTutucu;
    for (size_t i = 0; i < node->argumanlar.size(); ++i) {
        argumanTutucu.push_back(ifadeDegeriniAl(node->argumanlar[i].get()));
    }
    
    // İzole Scope (Ayrı RAM Segmenti) Oluştur. (Local / Private memory)
    std::unordered_map<std::string, std::string> lokalBellek;
    for (size_t i = 0; i < fonkTanim->parametreler.size(); ++i) {
        lokalBellek[fonkTanim->parametreler[i]] = argumanTutucu[i];
    }
    
    // Call stack içerisine Local bellek scope'unu pushla (İşletim sistemi mantığı ^_^)
    bellekStack.push_back(lokalBellek);
    
    std::string result = "";
    try {
        for (const auto& komut : fonkTanim->govde) {
            komutCalistir(komut.get());
        }
    } catch (const ReturnException& retEx) {
        result = retEx.deger; // Fonksiyon "dondur" keyiyle bir şey çıkardı, onu geri dönüş yap!
    }
    
    // Fonksiyon işi bittiğinde belleği (scope) RAM'den boşalt (Memory Leak'i önle)
    bellekStack.pop_back();
    
    return result;
}

std::string Interpreter::nesneYarat(NesneYaratmaNode* node) {
    if (sinifTanimlari.find(node->sinifIsmi) == sinifTanimlari.end()) {
        throw std::runtime_error("Olmayan bir siniftan Nesne (Object) yaratilamaz: " + node->sinifIsmi);
    }
    
    // Sınıfı bul ve içerisindeki başlangıç özelliklerini belleğe Orijinal Nesne formatında göm
    SinifTanimlamaNode* sTanim = sinifTanimlari[node->sinifIsmi];
    for (const auto& parca : sTanim->govde) {
        if (parca->tip == ASTTip::DEGISKEN_TANIMLAMA) {
            auto dNode = static_cast<DegiskenTanimlamaNode*>(parca.get());
            std::string deger = ifadeDegeriniAl(dNode->atananDeger.get());
            // Örn: Araba_hiz = "100" (Buradaki node->sinifIsmi şimdiki global referanstır)
            bellekYaz(node->sinifIsmi + "_" + dNode->degiskenIsmi, deger);
        }
    }
    
    // Obje bellekte `#OBJ:SınıfAdı` formatında izole tutulacak
    return "#OBJ:" + node->sinifIsmi;
}

std::string Interpreter::nesneErisimIslet(NesneErisimNode* node) {
    std::string hTip = ifadeDegeriniAl(node->nesneIfadesi.get()); // '#OBJ:Araba' dönmesi lazım
    
    if (hTip.rfind("#OBJ:", 0) != 0) {
        throw std::runtime_error("Sadece sinif nesnelerinin (.) elemanlarina erisilir.");
    }
    
    std::string gercekNesneAdresi = hTip.substr(5); // Araba
    
    // Aslında Sınıflardaki değişkenler "SınıfAdı.DegiskenAdı" formatıyla Globalde saklanarak pratik şekilde simulate ediliyor (Static approach)
    // Öğrenci projesi ve basit diller için OOP RAM referanslarını bu şekilde global değişkenler aracılığıyla birleştirmek stabil çalışır.
    std::string evrenselPusula = gercekNesneAdresi + "_" + node->ozellikIsmi; 
    
    try {
        return bellekGetir(evrenselPusula);
    } catch (...) {
        // Eğer böyle bir özellik tanımlanmamışsa otomatik boş dön, hatayı önle (Dinamik class yapısı)
        bellekYaz(evrenselPusula, "0");
        return "0";
    }
}
