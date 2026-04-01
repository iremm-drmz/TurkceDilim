#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "Lexer.h"
#include "Parser.h"
#include "Interpreter.h"

int main(int argc, char* argv[]) {
    std::string ornekKod;

    if (argc > 1) {
        // C# IDE'sinden gelen dosya yolu (argüman olarak geçirildi)
        std::ifstream dosya(argv[1]);
        if (dosya.is_open()) {
            std::stringstream buffer;
            buffer << dosya.rdbuf();
            ornekKod = buffer.str();
        } else {
            std::cerr << "HATA: Gonderilen kod dosyasi okunamadi: " << argv[1] << std::endl;
            return 1;
        }
    } else {
        // Hiçbir argüman gönderilmediyse standart test kodu
        ornekKod = 
            "sayi yas = 20;\n"
            "yazdir(\"Projemizin Motoru Calisiyor!\");\n"
            "yazdir(yas);\n";
    }

    try {
        // 1. Aşama: Lexer (Kelimelere ayır)
        Lexer lexer(ornekKod);
        auto tokenler = lexer.tokenlereAyir();

        // 2. Aşama: Parser (Ağaç oluştur ve gramer kurallarını denetle)
        Parser parser(tokenler);
        auto astAgaci = parser.parse();

        // 3. Aşama: Interpreter (Ağacı C++ komutları ile yürüt/çalıştır)
        Interpreter interpreter;
        interpreter.calistir(astAgaci);

    } catch (const std::exception& e) {
        // Eğer kullanıcı hatalı kod yazarsa (parantez vb. unutursa) hatayı yakalarız
        std::cerr << "SÖZDİZİMİ HATASI: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
