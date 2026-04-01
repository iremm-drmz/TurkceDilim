using System;
using System.Drawing;
using System.Windows.Forms;
using System.Diagnostics;
using System.IO;
using System.Text.RegularExpressions;

namespace TurkceDilimIDE
{
    public partial class Form1 : Form
    {
        private RichTextBox kodEditoru;
        private RichTextBox terminalEkrani;
        private RichTextBox satirNulari;
        private Button derleButonu;
        private Button calistirButonu;
        private Label baslikLabel;

        // V3: Terminal Yazı Animasyonu
        private System.Windows.Forms.Timer terminalAnimasyonTimer;
        private string yazdirilacakMetinTerminal;
        private int terminalYazdirmaIndeksi;

        // V3: Profesyonel IDE Eklentileri (Aşama 12 & 13)
        private TreeView dosyaGezgini;
        private ListBox intelliSenseMenu;
        private string[] anahtarKelimelerListe = { "yazdir", "sayi", "eger", "yoksa", "dongu", "fonksiyon", "dondur", "liste", "sinif", "yeni", "dene", "hataYakala" };
        
        // V4: Gelişmiş IDE Menüleri (Aşama 13)
        private MenuStrip ustMenu;
        private string secilenDosyaYolu = ""; // Kaydedilecek olan mevcut dosya

        public Form1()
        {
            ArayuzOlustur();
        }

        private void ArayuzOlustur()
        {
            // Form Ayarları (Modern ve Koyu Tema Hissi)
            this.Text = "TürkçeDilim Studio - Modern Kod Editörü";
            this.Size = new Size(1000, 750);
            this.StartPosition = FormStartPosition.CenterScreen;
            this.BackColor = Color.FromArgb(41, 41, 41); // Koyu arka plan
            this.Font = new Font("Segoe UI", 10F);

            // Üst Menü Çubuğu (Aşama 13 : Profesyonel Navigasyon)
            ustMenu = new MenuStrip();
            ustMenu.BackColor = Color.FromArgb(20, 20, 20);
            ustMenu.ForeColor = Color.LightGray;
            ustMenu.Font = new Font("Segoe UI", 9F);
            
            ToolStripMenuItem menuDosya = new ToolStripMenuItem("Dosya");
            ToolStripMenuItem itemYeni = new ToolStripMenuItem("Yenile / Temizle");
            itemYeni.Click += (s, e) => { kodEditoru.Clear(); secilenDosyaYolu = ""; terminalEkrani.Clear(); };
            ToolStripMenuItem itemKaydet = new ToolStripMenuItem("Kaydet (Ctrl+S)");
            itemKaydet.Click += ItemKaydet_Click;
            ToolStripMenuItem itemCikis = new ToolStripMenuItem("Çıkış");
            itemCikis.Click += (s, e) => { Application.Exit(); };
            
            menuDosya.DropDownItems.Add(itemYeni);
            menuDosya.DropDownItems.Add(itemKaydet);
            menuDosya.DropDownItems.Add(new ToolStripSeparator());
            menuDosya.DropDownItems.Add(itemCikis);
            ustMenu.Items.Add(menuDosya);
            this.MainMenuStrip = ustMenu;
            this.Controls.Add(ustMenu);

            // Üst Bar Paneli
            Panel ustPanel = new Panel();
            ustPanel.Dock = DockStyle.Top;
            ustPanel.Height = 60;
            ustPanel.BackColor = Color.FromArgb(30, 30, 30);
            this.Controls.Add(ustPanel);
            ustPanel.BringToFront(); // Menü çubuğunun sınırını ayarlamak için

            // Başlık
            baslikLabel = new Label();
            baslikLabel.Text = "✧ İrem'in Dili";  // Yeni ve daha havalı ikon (✧)
            baslikLabel.ForeColor = Color.FromArgb(255, 182, 193); // Açık Pembe Renkte Başlık
            baslikLabel.Font = new Font("Segoe UI Semilight", 16F, FontStyle.Italic); // Daha estetik duruş
            baslikLabel.Location = new Point(15, 12);
            baslikLabel.AutoSize = true;
            ustPanel.Controls.Add(baslikLabel);

            // Derle Butonu (Soft Pembe Serisi - 1)
            derleButonu = new Button();
            derleButonu.Text = "🔨 Derle";
            derleButonu.Location = new Point(680, 12);
            derleButonu.Size = new Size(130, 35);
            derleButonu.BackColor = Color.FromArgb(255, 192, 203); // Soft Pembe (Pink)
            derleButonu.ForeColor = Color.FromArgb(50, 50, 50); // Buton üstü yazı rengi
            derleButonu.FlatStyle = FlatStyle.Flat;
            derleButonu.FlatAppearance.BorderSize = 0;
            derleButonu.Font = new Font("Segoe UI", 10F, FontStyle.Bold);
            derleButonu.Cursor = Cursors.Hand;
            derleButonu.Click += new EventHandler(DerleButonu_Click);
            ustPanel.Controls.Add(derleButonu);

            // Çalıştır Butonu (Soft Pembe Serisi - 2)
            calistirButonu = new Button();
            calistirButonu.Text = "▶ Çalıştır";
            calistirButonu.Location = new Point(830, 12);
            calistirButonu.Size = new Size(130, 35);
            calistirButonu.BackColor = Color.FromArgb(255, 179, 198); // Biraz daha koyu pembe (Cherry Blossom)
            calistirButonu.ForeColor = Color.FromArgb(50, 50, 50);
            calistirButonu.FlatStyle = FlatStyle.Flat;
            calistirButonu.FlatAppearance.BorderSize = 0;
            calistirButonu.Font = new Font("Segoe UI", 10F, FontStyle.Bold);
            calistirButonu.Cursor = Cursors.Hand;
            calistirButonu.Click += new EventHandler(CalistirButonu_Click);
            ustPanel.Controls.Add(calistirButonu);

            // Sol Panel - Dosya Gezgini (Aşama 12)
            Label gezginBaslik = new Label();
            gezginBaslik.Text = "DOSYALAR";
            gezginBaslik.ForeColor = Color.DarkGray;
            gezginBaslik.Font = new Font("Segoe UI", 9F, FontStyle.Bold);
            gezginBaslik.Location = new Point(10, 90);
            gezginBaslik.AutoSize = true;
            this.Controls.Add(gezginBaslik);

            dosyaGezgini = new TreeView();
            dosyaGezgini.Location = new Point(10, 110);
            dosyaGezgini.Size = new Size(165, 365);
            dosyaGezgini.BackColor = Color.FromArgb(30, 30, 30);
            dosyaGezgini.ForeColor = Color.Silver;
            dosyaGezgini.Font = new Font("Segoe UI", 10F);
            dosyaGezgini.BorderStyle = BorderStyle.None;
            this.Controls.Add(dosyaGezgini);
            
            // Dosya Gezgini - Sağ Tık (Context) Menüsü
            ContextMenuStrip gezginMenusu = new ContextMenuStrip();
            gezginMenusu.BackColor = Color.FromArgb(45, 45, 48);
            gezginMenusu.ForeColor = Color.White;
            ToolStripMenuItem btnYeniDosya = new ToolStripMenuItem("📄 Yeni Dosya Ekle");
            ToolStripMenuItem btnYeniKlasor = new ToolStripMenuItem("📁 Yeni Klasör Ekle");
            ToolStripMenuItem btnYenidenAdlandir = new ToolStripMenuItem("✏️ Yeniden Adlandır");
            ToolStripMenuItem btnSil = new ToolStripMenuItem("❌ Sil / Kaldır");
            
            btnYeniDosya.Click += BtnYeniDosya_Click;
            btnYeniKlasor.Click += BtnYeniKlasor_Click;
            btnYenidenAdlandir.Click += BtnYenidenAdlandir_Click;
            btnSil.Click += BtnSil_Click;
            
            gezginMenusu.Items.Add(btnYeniDosya);
            gezginMenusu.Items.Add(btnYeniKlasor);
            gezginMenusu.Items.Add(new ToolStripSeparator());
            gezginMenusu.Items.Add(btnYenidenAdlandir);
            gezginMenusu.Items.Add(btnSil);
            dosyaGezgini.ContextMenuStrip = gezginMenusu;
            dosyaGezgini.NodeMouseClick += DosyaGezgini_NodeMouseClick; // Sağ tık algılaması için

            // Satır Numaraları Paneli (Yana Kaydırıldı)
            satirNulari = new RichTextBox();
            satirNulari.Location = new Point(185, 90);
            satirNulari.Size = new Size(40, 385);
            satirNulari.BackColor = Color.FromArgb(41, 41, 41);
            satirNulari.ForeColor = Color.DarkGray;
            satirNulari.Font = new Font("Segoe UI", 11F); 
            satirNulari.BorderStyle = BorderStyle.None;
            satirNulari.ScrollBars = RichTextBoxScrollBars.None;
            satirNulari.ReadOnly = true;
            this.Controls.Add(satirNulari);

            // Kod Editörü (Daraltıldı ve Yana Kaydırıldı)
            kodEditoru = new RichTextBox();
            kodEditoru.Location = new Point(225, 90);
            kodEditoru.Size = new Size(745, 385);
            kodEditoru.BackColor = Color.FromArgb(30, 30, 30);
            kodEditoru.ForeColor = Color.FromArgb(220, 220, 220); 
            kodEditoru.Font = new Font("Segoe UI", 11F); 
            kodEditoru.BorderStyle = BorderStyle.None;
            kodEditoru.AcceptsTab = true;
            kodEditoru.TextChanged += new EventHandler(KodEditoru_TextChanged);
            kodEditoru.VScroll += new EventHandler(KodEditoru_VScroll);
            this.Controls.Add(kodEditoru);
            
            // Otomatik Tamamlama Menüsü (IntelliSense)
            intelliSenseMenu = new ListBox();
            intelliSenseMenu.Visible = false; // Normalde gizli
            intelliSenseMenu.BackColor = Color.FromArgb(45, 45, 48);
            intelliSenseMenu.ForeColor = Color.White;
            intelliSenseMenu.Font = new Font("Consolas", 10F);
            intelliSenseMenu.BorderStyle = BorderStyle.FixedSingle;
            intelliSenseMenu.Items.AddRange(anahtarKelimelerListe);
            // Formun en üst katmanında durmalı
            this.Controls.Add(intelliSenseMenu);
            intelliSenseMenu.BringToFront();
            
            // Örnek Kod (Giriş)
            kodEditoru.Text = "sayi x = 5;\nsayi y = 10;\nyazdir(\"Projemiz muhtesem oldu!\");\nyazdir(x);";

            // Terminal (Alt Kısım)
            Label terminalLabel = new Label();
            terminalLabel.Text = ">_ Terminal Çıktısı:";
            terminalLabel.ForeColor = Color.Silver;
            terminalLabel.Font = new Font("Consolas", 10F, FontStyle.Italic);
            terminalLabel.Location = new Point(20, 485);
            terminalLabel.AutoSize = true;
            this.Controls.Add(terminalLabel);

            terminalEkrani = new RichTextBox();
            terminalEkrani.Location = new Point(20, 510);
            terminalEkrani.Size = new Size(950, 180);
            terminalEkrani.BackColor = Color.FromArgb(5, 5, 5); // Daha koyu / profesyonel arka plan
            terminalEkrani.ForeColor = Color.FromArgb(0, 180, 0); // Daha gerçekçi koyu hacker yeşili
            terminalEkrani.Font = new Font("Courier New", 10F, FontStyle.Regular); // İncelik ve daha küçük font
            terminalEkrani.BorderStyle = BorderStyle.None;
            terminalEkrani.ReadOnly = true; 
            this.Controls.Add(terminalEkrani);

            // Terminal Harf Harf Yazdırma (LED Hacker Efekti) Animasyon Motoru
            terminalAnimasyonTimer = new System.Windows.Forms.Timer();
            terminalAnimasyonTimer.Interval = 8; // 8 milisaniye hızında harf basar
            terminalAnimasyonTimer.Tick += new EventHandler(TerminalAnimasyon_Tick);
            
            SatirNumaralariniGuncelle();

            // Aşama 12 & 13: Ağaç, Menü ve Tamamlama Bağlantıları
            DosyaGezgininiYukle();
            kodEditoru.KeyDown += new KeyEventHandler(KodEditoru_KeyDown);
            intelliSenseMenu.DoubleClick += new EventHandler(IntelliSenseMenu_DoubleClick);
            dosyaGezgini.NodeMouseDoubleClick += new TreeNodeMouseClickEventHandler(DosyaGezgini_NodeMouseDoubleClick);
        }

        private void ItemKaydet_Click(object sender, EventArgs e)
        {
            if (string.IsNullOrEmpty(secilenDosyaYolu))
            {
                // Varsayılan temp veya yeni isim
                string projeKlasoru = AppDomain.CurrentDomain.BaseDirectory;
                secilenDosyaYolu = Path.Combine(projeKlasoru, "anaProje.tdil");
            }
            File.WriteAllText(secilenDosyaYolu, kodEditoru.Text);
            terminalEkrani.Clear();
            terminalEkrani.ForeColor = Color.LightSkyBlue;
            yazdirilacakMetinTerminal = "> Kod başarıyla " + Path.GetFileName(secilenDosyaYolu) + " dosyasına kaydedildi.\n";
            terminalYazdirmaIndeksi = 0;
            terminalAnimasyonTimer.Start();
            DosyaGezgininiYukle();
        }

        // V3 Animasyon Frame Tetikleyicisi
        private void TerminalAnimasyon_Tick(object sender, EventArgs e)
        {
            if (terminalYazdirmaIndeksi < yazdirilacakMetinTerminal.Length)
            {
                terminalEkrani.AppendText(yazdirilacakMetinTerminal[terminalYazdirmaIndeksi].ToString());
                terminalEkrani.ScrollToCaret(); // Her yazılan harfta ekranı aşağıya çeker
                terminalYazdirmaIndeksi++;
            }
            else
            {
                terminalAnimasyonTimer.Stop(); // Cümle bittiyse animasyon durur
            }
        }

        // ============================================
        // PROFESYONEL ÖZELLİKLER (RENKLENDİRME VS.)
        // ============================================
        
        private void KodEditoru_VScroll(object sender, EventArgs e)
        {
            // Editörü kaydırınca, satır numaralarını da eş zamanlı kaydırma
            Message msg = Message.Create(satirNulari.Handle, 0x115, new IntPtr(4), IntPtr.Zero); // 0x115 = WM_VSCROLL
            DefWndProc(ref msg);
        }

        private void SatirNumaralariniGuncelle()
        {
            Point pt = new Point(0, 0);
            int startL = kodEditoru.GetCharIndexFromPosition(pt);
            int startLine = kodEditoru.GetLineFromCharIndex(startL);
            pt.X = ClientRectangle.Width;
            pt.Y = ClientRectangle.Height;
            int endL = kodEditoru.GetCharIndexFromPosition(pt);
            int endLine = kodEditoru.GetLineFromCharIndex(endL);
            
            satirNulari.Text = "";
            for (int i = startLine; i <= endLine + 1; i++)
            {
                satirNulari.AppendText((i + 1) + "\n");
            }
        }

        private void KodEditoru_TextChanged(object sender, EventArgs e)
        {
            SatirNumaralariniGuncelle();
            
            // Syntax Highlighting (Canlı Renklendirme Mimarisi)
            // Cursor pozisyonunu kaybetmeden renklendirme (Ekran sarsılmasın diye)
            int cursorPosition = kodEditoru.SelectionStart;
            
            // 1) Önce tümünü varsayılan renge çevir
            kodEditoru.SelectAll();
            kodEditoru.SelectionColor = Color.FromArgb(220, 220, 220); // Normal kod gri/beyaz
            
            // 2) Kendi Dilimizin Anahtar Kelimelerini Mavi yap (sayi, yazdir vb.)
            SyntaxRenklendir(@"\b(yazdir|sayi|eger|yoksa|dongu)\b", Color.FromArgb(86, 156, 214));
            
            // 3) Metin Dizişlerini Turuncu yap (Örn: "Merhaba Hoca")
            SyntaxRenklendir("\".*?\"", Color.FromArgb(206, 145, 120));
            
            // 4) Rakamları Yeşilimsi yap (Örn: 5, 10)
            SyntaxRenklendir(@"\b\d+\b", Color.FromArgb(181, 206, 168));

            // Cursor'ı eski konumuna geri yükle
            kodEditoru.SelectionStart = cursorPosition;
            kodEditoru.SelectionLength = 0;
            kodEditoru.SelectionColor = Color.FromArgb(220, 220, 220); 

            // V3: Otomatik Tamamlama (Aşama 12) Kontrolünü Canlı Olarak Sağla
            IntelliSenseKontrol();
        }

        private void SyntaxRenklendir(string regexDesen, Color renk)
        {
            MatchCollection mantik = Regex.Matches(kodEditoru.Text, regexDesen);
            foreach (Match m in mantik)
            {
                kodEditoru.Select(m.Index, m.Length);
                kodEditoru.SelectionColor = renk;
            }
        }

        // ============================================
        // AŞAMA 12 & 13: DOSYA GEZGİNİ VE OTO-TAMAMLAMA
        // ============================================
        
        private void DosyaGezgininiYukle()
        {
            dosyaGezgini.Nodes.Clear();
            string projeKlasoru = AppDomain.CurrentDomain.BaseDirectory;
            
            TreeNode root = new TreeNode("📁 TurkceDilim Projesi");
            root.Tag = projeKlasoru;
            root.ForeColor = Color.Pink;
            dosyaGezgini.Nodes.Add(root);

            DiziniAgacaEkle(projeKlasoru, root);
            root.ExpandAll();
        }

        private void DiziniAgacaEkle(string dirPath, TreeNode parentNode)
        {
            DirectoryInfo di = new DirectoryInfo(dirPath);
            try {
                // Önce klasörleri listele (Recursive/Özyineli)
                foreach (DirectoryInfo d in di.GetDirectories()) {
                    TreeNode node = new TreeNode("📁 " + d.Name);
                    node.Tag = d.FullName;
                    node.ForeColor = Color.LightYellow;
                    parentNode.Nodes.Add(node);
                    DiziniAgacaEkle(d.FullName, node); 
                }
                // Sonra .tdil uzantılı kod dosyalarını listele
                foreach (FileInfo fi in di.GetFiles("*.tdil")) {
                    TreeNode node = new TreeNode("📄 " + fi.Name);
                    node.Tag = fi.FullName;
                    parentNode.Nodes.Add(node);
                }
            } catch { } // İzin verilmeyen klasörleri atlar
        }

        private void DosyaGezgini_NodeMouseClick(object sender, TreeNodeMouseClickEventArgs e)
        {
            // Sağ tuş ile ağaçtaki öğenin seçilmesini (Context Menu için) sağla
            if (e.Button == MouseButtons.Right) {
                dosyaGezgini.SelectedNode = e.Node;
            }
        }

        private void DosyaGezgini_NodeMouseDoubleClick(object sender, TreeNodeMouseClickEventArgs e)
        {
            if (e.Node.Tag != null)
            {
                string dosyaYolu = e.Node.Tag.ToString();
                if (File.Exists(dosyaYolu))
                {
                    kodEditoru.Text = File.ReadAllText(dosyaYolu);
                    secilenDosyaYolu = dosyaYolu; // Artık bu dosya üzerinde çalışıyoruz
                }
            }
        }

        private void KodEditoru_KeyDown(object sender, KeyEventArgs e)
        {
            if (intelliSenseMenu.Visible)
            {
                if (e.KeyCode == Keys.Down)
                {
                    if (intelliSenseMenu.SelectedIndex < intelliSenseMenu.Items.Count - 1)
                        intelliSenseMenu.SelectedIndex++;
                    e.Handled = true;
                    return;
                }
                if (e.KeyCode == Keys.Up)
                {
                    if (intelliSenseMenu.SelectedIndex > 0)
                        intelliSenseMenu.SelectedIndex--;
                    e.Handled = true;
                    return;
                }
                if (e.KeyCode == Keys.Enter || e.KeyCode == Keys.Tab)
                {
                    IntelliSenseTamamla();
                    e.Handled = true;
                    e.SuppressKeyPress = true; // Enter/Tab basılmasını engeller, liste dışına çıkmasını önler
                    return;
                }
                if (e.KeyCode == Keys.Escape || e.KeyCode == Keys.Space)
                {
                    intelliSenseMenu.Visible = false;
                }
            }
        }

        private void IntelliSenseMenu_DoubleClick(object sender, EventArgs e)
        {
            IntelliSenseTamamla();
        }

        private void IntelliSenseTamamla()
        {
            if (intelliSenseMenu.SelectedItem != null)
            {
                string secilenKelime = intelliSenseMenu.SelectedItem.ToString();
                
                int cursorPos = kodEditoru.SelectionStart;
                string text = kodEditoru.Text;
                
                int baslangic = cursorPos - 1;
                while (baslangic >= 0 && char.IsLetterOrDigit(text[baslangic]))
                {
                    baslangic--;
                }
                baslangic++; 
                
                int uzunluk = cursorPos - baslangic;
                if (uzunluk > 0)
                {
                    kodEditoru.Select(baslangic, uzunluk);
                    kodEditoru.SelectedText = secilenKelime;
                }
                
                intelliSenseMenu.Visible = false;
                kodEditoru.Focus();
                
                // Cursor'ı kelimenin sonuna al
                kodEditoru.SelectionStart = baslangic + secilenKelime.Length;
            }
        }

        private void IntelliSenseKontrol()
        {
            int cursorPos = kodEditoru.SelectionStart;
            if (cursorPos == 0) { intelliSenseMenu.Visible = false; return; }
            
            string text = kodEditoru.Text;
            int baslangic = cursorPos - 1;
            
            if (baslangic >= 0 && !char.IsLetterOrDigit(text[baslangic]))
            {
                intelliSenseMenu.Visible = false;
                return;
            }

            while (baslangic >= 0 && char.IsLetterOrDigit(text[baslangic]))
            {
                baslangic--;
            }
            baslangic++;
            
            string suankiKelime = text.Substring(baslangic, cursorPos - baslangic).ToLower();
            
            if (suankiKelime.Length > 0)
            {
                intelliSenseMenu.Items.Clear();
                foreach (string kelime in anahtarKelimelerListe)
                {
                    if (kelime.StartsWith(suankiKelime))
                    {
                        intelliSenseMenu.Items.Add(kelime);
                    }
                }
                
                if (intelliSenseMenu.Items.Count > 0)
                {
                    intelliSenseMenu.SelectedIndex = 0;
                    
                    // Pozisyonu belirle (Yazının altı hizada)
                    Point pt = kodEditoru.GetPositionFromCharIndex(baslangic);
                    pt.Y += (int)(kodEditoru.Font.Height * 1.5) + kodEditoru.Location.Y; 
                    pt.X += kodEditoru.Location.X;
                    
                    intelliSenseMenu.Location = pt;
                    intelliSenseMenu.Visible = true;
                    intelliSenseMenu.BringToFront();
                }
                else
                {
                    intelliSenseMenu.Visible = false;
                }
            }
            else
            {
                intelliSenseMenu.Visible = false;
            }
        }
        
        // --- Sağ Tık Gezgin Fonksiyonları (Aşama 13) ---
        private void BtnYeniDosya_Click(object sender, EventArgs e)
        {
            string secilenKlasor = SecilenKlasoruAl();
            string dosyaAdi = InputKutusuGoster("Yeni dosyanın ismini girin (ör: anaDosya):", "Yeni Dosya");
            if (!string.IsNullOrEmpty(dosyaAdi)) {
                if (!dosyaAdi.EndsWith(".tdil")) dosyaAdi += ".tdil";
                File.WriteAllText(Path.Combine(secilenKlasor, dosyaAdi), "");
                DosyaGezgininiYukle();
            }
        }

        private void BtnYeniKlasor_Click(object sender, EventArgs e)
        {
            string secilenKlasor = SecilenKlasoruAl();
            string klasorAdi = InputKutusuGoster("Yeni klasör ismini girin:", "Yeni Klasör");
            if (!string.IsNullOrEmpty(klasorAdi)) {
                Directory.CreateDirectory(Path.Combine(secilenKlasor, klasorAdi));
                DosyaGezgininiYukle();
            }
        }

        private void BtnSil_Click(object sender, EventArgs e)
        {
            if (dosyaGezgini.SelectedNode == null || dosyaGezgini.SelectedNode.Parent == null) return; // Kök dizin silinemez
            string yol = dosyaGezgini.SelectedNode.Tag.ToString();
            DialogResult sonuc = MessageBox.Show($"'{dosyaGezgini.SelectedNode.Text}' öğesini kalıcı olarak silmek istediğinize emin misiniz?", "Silme Onayı", MessageBoxButtons.YesNo, MessageBoxIcon.Warning);
            if (sonuc == DialogResult.Yes) {
                if (File.Exists(yol)) File.Delete(yol);
                else if (Directory.Exists(yol)) Directory.Delete(yol, true);
                DosyaGezgininiYukle();
                kodEditoru.Clear(); secilenDosyaYolu = "";
            }
        }

        private void BtnYenidenAdlandir_Click(object sender, EventArgs e)
        {
            if (dosyaGezgini.SelectedNode == null || dosyaGezgini.SelectedNode.Parent == null) return;
            string yol = dosyaGezgini.SelectedNode.Tag.ToString();
            string mevcurIsim = new DirectoryInfo(yol).Name;
            string yeniAd = InputKutusuGoster("Öğenin yeni adını girin:", "Yeniden Adlandır");
            
            if (!string.IsNullOrEmpty(yeniAd) && yeniAd != mevcurIsim) {
                string ebeveynDizin = Path.GetDirectoryName(yol);
                string yeniYol = Path.Combine(ebeveynDizin, yeniAd);
                
                if (File.Exists(yol)) {
                    if (!yeniYol.EndsWith(".tdil")) yeniYol += ".tdil";
                    File.Move(yol, yeniYol);
                } else if (Directory.Exists(yol)) {
                    Directory.Move(yol, yeniYol);
                }
                DosyaGezgininiYukle();
            }
        }

        private string SecilenKlasoruAl()
        {
            if (dosyaGezgini.SelectedNode != null && dosyaGezgini.SelectedNode.Tag != null) {
                string yol = dosyaGezgini.SelectedNode.Tag.ToString();
                return Directory.Exists(yol) ? yol : Path.GetDirectoryName(yol);
            }
            return AppDomain.CurrentDomain.BaseDirectory;
        }

        // Basit Veri Giriş Kutusu Aracı (InputBox)
        private string InputKutusuGoster(string yazi, string baslik)
        {
            Form form = new Form()
            {
                Width = 400, Height = 170,
                FormBorderStyle = FormBorderStyle.FixedDialog,
                Text = baslik, StartPosition = FormStartPosition.CenterScreen,
                BackColor = Color.FromArgb(41, 41, 41), ForeColor = Color.White
            };
            Label textLabel = new Label() { Left = 20, Top = 20, Text = yazi, Width = 350 };
            TextBox textBox = new TextBox() { Left = 20, Top = 50, Width = 340, BackColor = Color.FromArgb(60,60,60), ForeColor = Color.White };
            Button btnOnay = new Button() { Text = "Uygula", Left = 260, Top = 90, Width = 100, DialogResult = DialogResult.OK, BackColor = Color.FromArgb(80,80,80), FlatStyle = FlatStyle.Flat };
            
            btnOnay.Click += (sender, e) => { form.Close(); };
            form.Controls.Add(textLabel);
            form.Controls.Add(textBox);
            form.Controls.Add(btnOnay);
            form.AcceptButton = btnOnay;

            return form.ShowDialog() == DialogResult.OK ? textBox.Text : "";
        }

        private void DerleButonu_Click(object sender, EventArgs e)
        {
            yazdirilacakMetinTerminal = "> Kodunuz belleğe başarıyla kaydedildi...\n> Çalıştır komutu bekleniyor.\n";
            terminalEkrani.ForeColor = Color.LightSkyBlue; // Sadece Derle işlemi mavi
            
            // Animasyonu Baştan Başlat
            terminalEkrani.Clear();
            terminalYazdirmaIndeksi = 0;
            terminalAnimasyonTimer.Start();
            
            // Kullanıcının yazdığı kodları şimdiden belgeye kaydet (Sadece derle mantığı)
            string projeKlasoru = AppDomain.CurrentDomain.BaseDirectory;
            string tempDosyaYolu;
            if (string.IsNullOrEmpty(secilenDosyaYolu)) {
                // Herhangi bir dosya ağaçtan seçili değilse temp bellek kullan
                tempDosyaYolu = Path.Combine(projeKlasoru, "gecici_kod.tdil");
            } else {
                // Seçili dizini kullan
                tempDosyaYolu = secilenDosyaYolu;
            }
            File.WriteAllText(tempDosyaYolu, kodEditoru.Text);
        }

        private void CalistirButonu_Click(object sender, EventArgs e)
        {
            // Eğer önceki kodların animasyonu bitmediyse önce sustur
            terminalAnimasyonTimer.Stop();
            
            // Projenin çalıştırıldığı yer
            string projeKlasoru = AppDomain.CurrentDomain.BaseDirectory;
            
            // Geçici .tdil dosyası veya seçili aktif dosya
            string tempDosyaYolu;
            if (string.IsNullOrEmpty(secilenDosyaYolu)) {
                tempDosyaYolu = Path.Combine(projeKlasoru, "gecici_kod.tdil");
            } else {
                tempDosyaYolu = secilenDosyaYolu;
            }
            File.WriteAllText(tempDosyaYolu, kodEditoru.Text);

            // Hataya Göre Exe Yolu Hesaplaması Mimarisi (Kesin Çözüm)
            // Eğer Publish üzerinden çalışıyorsa backend klasörü çok yukarıdadır.
            // Bu yüzden masaüstündeki ana projemizin kök klasöründeki backend\dilim.exe'yi mutlak (absolute) yol veriyoruz.
            string cppExeYolu = @"C:\Users\iremm\Desktop\TurkceDilim\backend\dilim.exe";

            try 
            {
                Process kaynakKodCalistirici = new Process();
                kaynakKodCalistirici.StartInfo.FileName = cppExeYolu;
                kaynakKodCalistirici.StartInfo.Arguments = "\"" + tempDosyaYolu + "\""; // Boşluklu dizinler için tırnak eklendi
                kaynakKodCalistirici.StartInfo.UseShellExecute = false;
                kaynakKodCalistirici.StartInfo.RedirectStandardOutput = true;
                kaynakKodCalistirici.StartInfo.RedirectStandardError = true;
                kaynakKodCalistirici.StartInfo.CreateNoWindow = true;

                kaynakKodCalistirici.Start();

                string cikti = kaynakKodCalistirici.StandardOutput.ReadToEnd();
                string hata = kaynakKodCalistirici.StandardError.ReadToEnd();
                
                kaynakKodCalistirici.WaitForExit();

                if (!string.IsNullOrEmpty(hata)) {
                    terminalEkrani.ForeColor = Color.Red;
                    yazdirilacakMetinTerminal = "HATA MESAJI (Core Exception):\n" + hata + "\n";
                } else {
                    terminalEkrani.ForeColor = Color.FromArgb(0, 180, 0); // Koyu Hacker Yesili
                    yazdirilacakMetinTerminal = cikti + "\n";
                }
                
                // LED Animasyonu Başlat
                terminalEkrani.Clear();
                terminalYazdirmaIndeksi = 0;
                terminalAnimasyonTimer.Start();
            }
            catch (Exception ex)
            {
                terminalEkrani.ForeColor = Color.Red;
                yazdirilacakMetinTerminal = "[!] Sistem Hatası: C++ motoru çalısıtırılamadı.\n" + ex.Message;
                terminalEkrani.Clear();
                terminalYazdirmaIndeksi = 0;
                terminalAnimasyonTimer.Start();
            }
        }
    }
}
