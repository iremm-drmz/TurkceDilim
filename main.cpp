#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

// Hafıza (Değişkenler)
map<string, int> hafiza;

// Metin temizleme fonksiyonu
string temizle(string s) {
    if(s.empty()) return s;
    s.erase(0, s.find_first_not_of(" \t\r\n"));
    s.erase(s.find_last_not_of(" \t\r\n") + 1);
    return s;
}

// Komutları yorumlayan fonksiyon
void Yorumla(string satir) {
    satir = temizle(satir);
    if (satir.empty()) return;

    // --- RENK KOMUTLARI ---
    if (satir == "mavi_yap") { system("color 3"); return; }
    if (satir == "yesil_yap") { system("color 2"); return; }
    if (satir == "kirmizi_yap") { system("color 4"); return; }
    if (satir == "beyaz_yap") { system("color 7"); return; }

    // --- YAZDIRMA KOMUTU ---
    if (satir.find("yazdir") == 0) {
        string icerik = satir.substr(7);
        // Tırnak işaretlerini kaldır
        icerik.erase(remove(icerik.begin(), icerik.end(), '\"'), icerik.end());
        
        if (hafiza.count(icerik)) cout << hafiza[icerik] << endl;
        else cout << icerik << endl;
    }
    // --- DEĞİŞKEN ATAMA (örn: puan = 85) ---
    else if (satir.find("=") != string::npos && satir.find("==") == string::npos && satir.find("eger") == string::npos) {
        size_t esit = satir.find('=');
        string ad = temizle(satir.substr(0, esit));
        try {
            int deger = stoi(temizle(satir.substr(esit + 1)));
            hafiza[ad] = deger;
        } catch (...) {}
    }
}

int main() {
    // Başlangıçta terminali beyaza ayarla
    system("color 7");
    
    ifstream dosya("kod.tr");
    vector<string> satirlar;
    string satir;

    if (dosya.is_open()) {
        while (getline(dosya, satir)) satirlar.push_back(satir);
        dosya.close();

        cout << "--- CPP TURKCE INTERPRETER AKTIF ---" << endl;

        for (int i = 0; i < (int)satirlar.size(); i++) {
            string s = temizle(satirlar[i]);
            if (s.empty()) continue;

            // 1. EĞER (IF) - DEĞİLSE (ELSE) BLOK YÖNETİMİ
            if (s.find("eger") == 0) {
                // Şartı kontrol et (örn: eger puan > 50)
                string icerik = s.substr(5); 
                size_t bosluk = icerik.find(' ');
                string degisken = temizle(icerik.substr(0, bosluk));
                
                bool sartSaglandi = false;
                if (hafiza.count(degisken)) {
                    int mevcut = hafiza[degisken];
                    if (icerik.find(">") != string::npos) sartSaglandi = (mevcut > 50);
                    else if (icerik.find("<") != string::npos) sartSaglandi = (mevcut < 50);
                    else if (icerik.find("==") != string::npos) sartSaglandi = (mevcut == 50);
                }

                // degilse satırının yerini bul
                int degilseIdx = -1;
                for(int k = i + 1; k < (int)satirlar.size(); k++) {
                    if(temizle(satirlar[k]) == "degilse") { degilseIdx = k; break; }
                }

                if (sartSaglandi) {
                    // Şart doğruysa: eger ile degilse (veya dosya sonu) arasını çalıştır
                    int sinir = (degilseIdx != -1) ? degilseIdx : (int)satirlar.size();
                    for(int j = i + 1; j < sinir; j++) Yorumla(satirlar[j]);
                } 
                else if (degilseIdx != -1) {
                    // Şart yanlışsa: degilse'den sonrasını çalıştır
                    for(int j = degilseIdx + 1; j < (int)satirlar.size(); j++) {
                        string sonraki = temizle(satirlar[j]);
                        // Başka bir eger veya bitti görene kadar devam et
                        if(sonraki.find("eger") == 0 || sonraki == "bitti") break;
                        Yorumla(satirlar[j]);
                    }
                }

                // Ana okuyucuyu bloğun bittiği yere zıplat
                if (degilseIdx != -1) {
                    int atla = degilseIdx;
                    for(int m = degilseIdx + 1; m < (int)satirlar.size(); m++) {
                        string k = temizle(satirlar[m]);
                        if(k.find("eger") == 0 || k == "bitti") { atla = m - 1; break; }
                        atla = m;
                    }
                    i = atla;
                } else {
                    i = i + 1; 
                }
                continue;
            }

            // 2. DÖNGÜ (DONGU) MANTIĞI
            if (s.find("dongu") == 0) {
                try {
                    int tekrar = stoi(s.substr(6));
                    int bas = i + 1;
                    int bit = -1;
                    for(int k = bas; k < (int)satirlar.size(); k++) {
                        if(temizle(satirlar[k]) == "bitti") { bit = k; break; }
                    }
                    if(bit != -1) {
                        for(int t=0; t<tekrar; t++) {
                            for(int j=bas; j<bit; j++) Yorumla(satirlar[j]);
                        }
                        i = bit;
                    }
                } catch (...) {}
                continue;
            }

            // NORMAL KOMUTLAR (Renk, Yazdır vs.)
            Yorumla(s);
        }
    } else {
        cout << "Hata: kod.tr dosyasi bulunamadi!" << endl;
    }

    // Program biterken terminali beyaza döndür
    system("color 7"); 
    cout << "\nProgram tamamlandi. Cikmak icin bir tusa basin." << endl;
    system("pause");
    return 0;
}