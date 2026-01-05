========================================================================
DERS: Bilgisayar Grafikleri
PROJE ADI: Minecraft Köyü
ÖĞRENCİ AD SOYAD: Yusuf Ziya Demirbaş
ÖĞRENCİ NO: 21401924
========================================================================

Bu proje, C++ ve OpenGL (GLUT) kütüphaneleri kullanılarak geliştirilmiş, 
Minecraft oyunundan esinlenen bir 3B dünya simülasyonudur. Proje kapsamında
prosedürel arazi oluşturma, dinamik ışıklandırma, hiyerarşik modelleme 
(karakter animasyonu) ve fizik tabanlı hareket (yerçekimi, çarpışma) 
teknikleri uygulanmıştır.

NASIL DERLENİR VE ÇALIŞTIRILIR?

A. MacOS (Terminal Üzerinden):
------------------------------
Mac sistemlerde (Apple Silicon M1/M2 dahil) yerleşik OpenGL framework'ü 
kullanılmaktadır. Terminali açın ve kaynak kodun olduğu dizine giderek 
aşağıdaki komutu yazın:

   g++ main.cpp -o minecraft -framework OpenGL -framework GLUT -Wno-deprecated
   ./minecraft

B. Linux (Ubuntu/Debian):
-------------------------
Öncelikle gerekli kütüphanelerin yüklü olduğundan emin olun:
(sudo apt-get install freeglut3-dev)

   g++ main.cpp -o minecraft -lGL -lGLU -lglut -lm
   ./minecraft

C. Windows (MinGW veya Visual Studio):
--------------------------------------
Gerekli FreeGLUT ve OpenGL kütüphanelerinin linker ayarlarını yaptıktan sonra:
   g++ main.cpp -o minecraft -lfreeglut -lopengl32 -lglu32

[3. KONTROLLER]

Klavye:
  - W: İleri yürü
  - S: Geri yürü
  - A: Sola dön 
  - D: Sağa dön 
  - SPACE: Zıpla 
  - ESC: Oyundan çık

Mouse:
  - Fareyi sağa/sola çevir: Karakterin yönünü değiştirir (Yaw)
  - Fareyi yukarı/aşağı çevir: Kameranın açısını değiştirir (Pitch)


KOD YAPISI VE FONKSİYONLAR

Kod modüler bir yapıda tasarlanmıştır. Temel fonksiyonlar şunlardır:

1. init(): 
   - OpenGL başlangıç ayarlarını yapar (Derinlik testi, Işıklandırma, Sis).
   - generateTerrain() fonksiyonunu çağırarak haritayı oluşturur.

2. generateTerrain():
   - 40x40'lık bir grid üzerinde rastgele yükseklik haritası oluşturur.
   - Köy meydanını düzleştirir, diğer bölgelere rastgele ağaç/çiçek atar.

3. display():
   - Sonsuz döngüde sahneyi çizen ana fonksiyondur.
   - Güneşin konumunu hesaplar, gökyüzü rengini (Gündüz/Gece) ayarlar.
   - Işık kaynağını (GL_LIGHT0) günün saatine göre konumlandırır ve rengini değiştirir.
   - Kamerayı (gluLookAt) hesaplar ve nesneleri (drawSteve, drawHouse vb.) çizer.

4. timer(int v):
   - Oyunun fizik motorudur. 60 FPS hedefler.
   - Güneş açısını artırır.
   - Yerçekimi (Gravity) ve zıplama fiziğini hesaplar.
   - Çarpışma algılama (Collision Detection) yaparak karakterin blokların 
     içinden geçmesini engeller.

5. mouseMotion(x, y) & keyboard(key):
   - Kullanıcı girdilerini işler. Mouse hareketini kamera açısına, 
     klavye girdilerini karakter hızına dönüştürür.

6. Çizim Fonksiyonları:
   - drawSteve(): Hiyerarşik modelleme ile karakteri ve yürüyüş animasyonunu çizer.
   - drawHouse(), drawTree(), drawVillager(): Küplerden oluşan karmaşık objeleri çizer.



