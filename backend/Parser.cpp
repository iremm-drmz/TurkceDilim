#include "Parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& tokenler) : tokenler(tokenler), mevcutKonum(0) {}

Token Parser::anlikToken() {
    if (bittiMi()) return tokenler.back(); 
    return tokenler[mevcutKonum];
}

Token Parser::oncekiToken() {
    if (mevcutKonum == 0) return tokenler[0];
    return tokenler[mevcutKonum - 1];
}

Token Parser::siradakiToken() {
    if (!bittiMi()) {
        mevcutKonum++;
    }
    return oncekiToken();
}

bool Parser::bittiMi() {
    return mevcutKonum >= tokenler.size() || tokenler[mevcutKonum].tur == TokenType::DOSYA_SONU;
}

Token Parser::tokenTuket(TokenType beklenenTip, const std::string& hataMesaji) {
    if (anlikToken().tur == beklenenTip) {
        return siradakiToken();
    }
    throw std::runtime_error("Sentaks Hatasi: " + hataMesaji + " Bulunan: '" + anlikToken().deger + "'");
}

void Parser::satirSonuTuket() { 
    bool tuketildi = false;
    while (!bittiMi() && (anlikToken().tur == TokenType::YENI_SATIR || anlikToken().tur == TokenType::NOKTALI_VIRGUL)) {
        siradakiToken();
        tuketildi = true;
    }
    
    if (bittiMi() || anlikToken().tur == TokenType::SAG_KUMELI) return; 
    
    if (!tuketildi) {
        throw std::runtime_error("Komutun sonu anlasilamadi! Lutfen alt satira gecin (veya ';' kullanin). \nBulunan: '" + anlikToken().deger + "'");
    }
}

std::unique_ptr<ProgramNode> Parser::parse() {
    auto program = std::make_unique<ProgramNode>();
    while (!bittiMi()) {
        auto komut = komutCozumle();
        if (komut) {
            program->ifadeler.push_back(std::move(komut));
        }
    }
    return program;
}

std::unique_ptr<ASTNode> Parser::komutCozumle() {
    while (!bittiMi() && (anlikToken().tur == TokenType::YENI_SATIR || anlikToken().tur == TokenType::NOKTALI_VIRGUL)) {
        siradakiToken();
    }
    if (bittiMi()) return nullptr;

    if (anlikToken().tur == TokenType::SAYI) {
        return degiskenTanimlamaCozumle();
    } else if (anlikToken().tur == TokenType::YAZDIR) {
        return yazdirmaCozumle();
    } else if (anlikToken().tur == TokenType::FONKSIYON) {     // V2: Fonksiyon Tanımlama
        return fonksiyonTanimlamaCozumle();
    } else if (anlikToken().tur == TokenType::DONDUR) {        // V2: Fonksiyon Return
        return dondurCozumle();
    } else if (anlikToken().tur == TokenType::SINIF) {         // V3: Sınıf Tanımlama
        return sinifTanimlamaCozumle();
    } else if (anlikToken().tur == TokenType::DENE) {          // V3: Try-Catch Blokları
        return deneYakalaCozumle();
    }
    
    // Sadece ifade varsa (Örn: fonksiyon(); gibi, atanmayan) 
    auto ifade = ifadeCozumle();
    
    if (!bittiMi() && anlikToken().tur == TokenType::ESIT) {
        if (ifade->tip == ASTTip::KIMLIK_DEGERI) {
            std::string dIsim = static_cast<KimlikNode*>(ifade.get())->isim;
            siradakiToken(); // '=' isaretini tüket
            auto deger = ifadeCozumle();
            satirSonuTuket();
            return std::make_unique<DegiskenAtamaNode>(dIsim, std::move(deger));
        } else {
            throw std::runtime_error("Atama islemi sol tarafta gecerli bir degisken ismi gerektirir.");
        }
    }
    
    satirSonuTuket();
    return ifade;
}

std::unique_ptr<ASTNode> Parser::fonksiyonTanimlamaCozumle() {
    tokenTuket(TokenType::FONKSIYON, "'fonksiyon' kelimesi eksik.");
    Token isimToken = tokenTuket(TokenType::KIMLIK, "Fonksiyon icin bir isim belirtmelisiniz.");
    
    tokenTuket(TokenType::SOL_PARANTEZ, "Fonksiyon isimden sonra '(' baslamali.");
    std::vector<std::string> parametreler;
    if (anlikToken().tur != TokenType::SAG_PARANTEZ) {
        do {
            Token p = tokenTuket(TokenType::KIMLIK, "Parametre degiskeni eksik.");
            parametreler.push_back(p.deger);
            if (anlikToken().tur == TokenType::VIRGUL) {
                siradakiToken();
            } else {
                break;
            }
        } while (true);
    }
    tokenTuket(TokenType::SAG_PARANTEZ, "Parametreler ')' ile kapanmali.");
    
    tokenTuket(TokenType::SOL_KUMELI, "Fonksiyon govdesi '{' ile baslamali.");
    std::vector<std::unique_ptr<ASTNode>> govde;
    
    while (!bittiMi() && anlikToken().tur != TokenType::SAG_KUMELI) {
        if (anlikToken().tur == TokenType::YENI_SATIR || anlikToken().tur == TokenType::NOKTALI_VIRGUL) {
            siradakiToken();
            continue;
        }
        auto komut = komutCozumle();
        if (komut) govde.push_back(std::move(komut));
    }
    tokenTuket(TokenType::SAG_KUMELI, "Fonksiyon govdesi '}' ile bitirilmeli.");
    
    return std::make_unique<FonksiyonTanimlamaNode>(isimToken.deger, parametreler, std::move(govde));
}

std::unique_ptr<ASTNode> Parser::dondurCozumle() {
    tokenTuket(TokenType::DONDUR, "'dondur' beklenen sekilde kullanilamadi.");
    auto ifade = ifadeCozumle();
    satirSonuTuket();
    return std::make_unique<DondurNode>(std::move(ifade));
}

std::unique_ptr<ASTNode> Parser::sinifTanimlamaCozumle() {
    tokenTuket(TokenType::SINIF, "'sinif' kelimesi eksik.");
    Token isimToken = tokenTuket(TokenType::KIMLIK, "Sinif icin bir isim belirtmelisiniz.");
    tokenTuket(TokenType::SOL_KUMELI, "Sinif govdesi '{' ile baslamali.");
    
    std::vector<std::unique_ptr<ASTNode>> govde;
    while (!bittiMi() && anlikToken().tur != TokenType::SAG_KUMELI) {
        if (anlikToken().tur == TokenType::YENI_SATIR || anlikToken().tur == TokenType::NOKTALI_VIRGUL) {
            siradakiToken();
            continue;
        }
        auto komut = komutCozumle();
        if (komut) govde.push_back(std::move(komut));
    }
    tokenTuket(TokenType::SAG_KUMELI, "Sinif govdesi '}' ile bitirilmeli.");
    
    return std::make_unique<SinifTanimlamaNode>(isimToken.deger, std::move(govde));
}

std::unique_ptr<ASTNode> Parser::deneYakalaCozumle() {
    tokenTuket(TokenType::DENE, "'dene' kelimesi eksik.");
    tokenTuket(TokenType::SOL_KUMELI, "Dene bloğu '{' ile baslamali.");
    std::vector<std::unique_ptr<ASTNode>> deneGovde;
    
    while (!bittiMi() && anlikToken().tur != TokenType::SAG_KUMELI) {
        auto komut = komutCozumle();
        if (komut) deneGovde.push_back(std::move(komut));
    }
    tokenTuket(TokenType::SAG_KUMELI, "dene blok govdesi '}' ile bitirilmeli.");
    
    tokenTuket(TokenType::HATA_YAKALA, "dene isleminden sonra 'hataYakala' gelmeli.");
    tokenTuket(TokenType::SOL_PARANTEZ, "Hata degiskeni icin '(' acilmali.");
    Token hataDegiskeni = tokenTuket(TokenType::KIMLIK, "Hata mesaji degisken ismi eksik.");
    tokenTuket(TokenType::SAG_PARANTEZ, "Hata degiskeni ')' ile kapanmali.");
    
    tokenTuket(TokenType::SOL_KUMELI, "hataYakala bloğu '{' ile baslamali.");
    std::vector<std::unique_ptr<ASTNode>> yakalaGovde;
    while (!bittiMi() && anlikToken().tur != TokenType::SAG_KUMELI) {
        auto komut = komutCozumle();
        if (komut) yakalaGovde.push_back(std::move(komut));
    }
    tokenTuket(TokenType::SAG_KUMELI, "hataYakala blok govdesi '}' ile bitirilmeli.");
    
    return std::make_unique<DeneYakalaNode>(std::move(deneGovde), hataDegiskeni.deger, std::move(yakalaGovde));
}

std::unique_ptr<ASTNode> Parser::degiskenTanimlamaCozumle() {
    tokenTuket(TokenType::SAYI, "'sayi' anahtar kelimesi bekleniyordu.");
    Token isimToken = tokenTuket(TokenType::KIMLIK, "Degisken ismi bekleniyordu.");
    tokenTuket(TokenType::ESIT, "'=' operatoru bekleniyordu.");
    auto deger = ifadeCozumle(); 
    satirSonuTuket(); 
    return std::make_unique<DegiskenTanimlamaNode>(isimToken.deger, std::move(deger));
}

std::unique_ptr<ASTNode> Parser::yazdirmaCozumle() {
    tokenTuket(TokenType::YAZDIR, "'yazdir' komutu eksik.");
    tokenTuket(TokenType::SOL_PARANTEZ, "'yazdir' komutundan sonra '(' bekleniyordu.");
    auto ifade = ifadeCozumle(); 
    tokenTuket(TokenType::SAG_PARANTEZ, "Yazdirma isleminde ')' bekleniyordu.");
    satirSonuTuket();
    return std::make_unique<YazdirmaNode>(std::move(ifade));
}

std::unique_ptr<ASTNode> Parser::ifadeCozumle() {
    return ikiliIslemToplamaCikarma();
}

std::unique_ptr<ASTNode> Parser::ikiliIslemToplamaCikarma() {
    auto sol = ikiliIslemCarpmaBolme(); 
    while (!bittiMi() && (anlikToken().tur == TokenType::ARTI || anlikToken().tur == TokenType::EKSI)) {
        TokenType islemOp = anlikToken().tur;
        siradakiToken(); 
        auto sag = ikiliIslemCarpmaBolme(); 
        sol = std::make_unique<MatematikNode>(std::move(sol), islemOp, std::move(sag));
    }
    return sol;
}

std::unique_ptr<ASTNode> Parser::ikiliIslemCarpmaBolme() {
    auto sol = temelDegerCozumle(); 
    
    while (!bittiMi() && (anlikToken().tur == TokenType::CARPI || anlikToken().tur == TokenType::BOLU)) {
        TokenType islemOp = anlikToken().tur;
        siradakiToken(); 
        auto sag = temelDegerCozumle();
        sol = std::make_unique<MatematikNode>(std::move(sol), islemOp, std::move(sag));
    }
    return sol;
}

std::unique_ptr<ASTNode> Parser::temelDegerCozumle() {
    Token tok = anlikToken();
    
    if (tok.tur == TokenType::RAKAM) {
        siradakiToken();
        return std::make_unique<SayiNode>(tok.deger);
    } else if (tok.tur == TokenType::METIN) {
        siradakiToken();
        return std::make_unique<MetinNode>(tok.deger);
    } else if (tok.tur == TokenType::KIMLIK) {
        siradakiToken();
        
        // V2: Fonksiyon Çağırma Mimarisi eklendi
        if (!bittiMi() && anlikToken().tur == TokenType::SOL_PARANTEZ) {
            siradakiToken(); // '('
            std::vector<std::unique_ptr<ASTNode>> argumanlar;
            if (anlikToken().tur != TokenType::SAG_PARANTEZ) {
                do {
                    argumanlar.push_back(ifadeCozumle());
                    if (anlikToken().tur == TokenType::VIRGUL) {
                        siradakiToken();
                    } else {
                        break;
                    }
                } while(true);
            }
            tokenTuket(TokenType::SAG_PARANTEZ, "Fonksiyon kullanirken sag parantez ')'' unutuldu.");
            return std::make_unique<FonksiyonCagirmaNode>(tok.deger, std::move(argumanlar));
        }

        // V3: Liste/Dizi Elemanına Index İle Erişim (örn: yaslar[0])
        auto kimlikNode = std::make_unique<KimlikNode>(tok.deger);
        if (!bittiMi() && anlikToken().tur == TokenType::SOL_DIZI) {
            siradakiToken(); // '['
            kimlikNode->indeksDegeri = ifadeCozumle(); // index numarası veya değişkeni
            tokenTuket(TokenType::SAG_DIZI, "Dizi indeksi ']' ile kapatilmali.");
        }
        
        // V3: Nesne Yönelimli Programlama - Nokta ile class özellikleri (örn: kisi.yas)
        if (!bittiMi() && anlikToken().tur == TokenType::NOKTA) {
            siradakiToken(); // '.'
            Token ozellikTok = tokenTuket(TokenType::KIMLIK, "Noktadan sonra ulasilacak nesne ozelligi belirtilmeli.");
            
            // Eğer kisi.selamVer() gibi bir class fonksiyonu istenirse
            if (!bittiMi() && anlikToken().tur == TokenType::SOL_PARANTEZ) {
                siradakiToken(); // '('
                std::vector<std::unique_ptr<ASTNode>> argumanlar;
                if (anlikToken().tur != TokenType::SAG_PARANTEZ) {
                    do {
                        argumanlar.push_back(ifadeCozumle());
                        if (anlikToken().tur == TokenType::VIRGUL) { siradakiToken(); } 
                        else { break; }
                    } while(true);
                }
                tokenTuket(TokenType::SAG_PARANTEZ, "Sinif Fonksiyonu kullanirken sag parantez ')'' unutuldu.");
                
                // Bunu özel bir metot çağırması olarak işle (kisi nesnesi parametre olarak en başta gider)
                std::vector<std::unique_ptr<ASTNode>> classFonkArgumanlari;
                classFonkArgumanlari.push_back(std::move(kimlikNode)); // This/Self nesnesi gizli pass edilir.
                for(auto& a : argumanlar) classFonkArgumanlari.push_back(std::move(a));
                
                return std::make_unique<FonksiyonCagirmaNode>(ozellikTok.deger, std::move(classFonkArgumanlari));
            }
            
            return std::make_unique<NesneErisimNode>(std::move(kimlikNode), ozellikTok.deger);
        }
        
        return kimlikNode;
        
    } else if (tok.tur == TokenType::SOL_DIZI) {
        // V3: Yeni Liste Oluşturma (örn: [10, 20, "selam"])
        siradakiToken(); // '['
        std::vector<std::unique_ptr<ASTNode>> elemanlar;
        if (anlikToken().tur != TokenType::SAG_DIZI) {
            do {
                elemanlar.push_back(ifadeCozumle());
                if (anlikToken().tur == TokenType::VIRGUL) {
                    siradakiToken();
                } else {
                    break;
                }
            } while(true);
        }
        tokenTuket(TokenType::SAG_DIZI, "Liste dizeleri ']' ile bitmelidir.");
        return std::make_unique<ListeNode>(std::move(elemanlar));
        
    } else if (tok.tur == TokenType::SOL_PARANTEZ) {
        siradakiToken(); 
        auto icIfade = ifadeCozumle(); 
        tokenTuket(TokenType::SAG_PARANTEZ, "AciK kalan parantez ')' kapatilmali.");
        return icIfade;
    } else if (tok.tur == TokenType::VE_ISARETI) {
    } else if (tok.tur == TokenType::YENI) {
        // V3: Nesne Yaratma (örn: kisi = yeni Insan())
        siradakiToken(); 
        Token sinifAdiTok = tokenTuket(TokenType::KIMLIK, "yeni kelimesinden sonra bir sinif ismi beklenir.");
        tokenTuket(TokenType::SOL_PARANTEZ, "Nesne olustururken () bekliyorum.");
        tokenTuket(TokenType::SAG_PARANTEZ, "Nesne olustururken () bekliyorum.");
        return std::make_unique<NesneYaratmaNode>(sinifAdiTok.deger);
    }
    
    throw std::runtime_error("Tanimlanmayan veya hatali islem. Algilanan: '" + tok.deger + "'");
}
