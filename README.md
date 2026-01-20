📚 KİTAP ÖNERİ VE TAKİP SİSTEMİ
Algoritma ve Programlamaya Giriş : Güz Dönemi Bitirme Projesi

🔗 Bu proje, kullanıcının okuma alışkanlıklarını analiz ederek kişiselleştirilmiş kitap önerileri sunan ve okuma listesini yöneten C tabanlı bir terminal uygulamasıdır. 150 kitaplık geniş bir veri kümesini kullanarak kullanıcı tercihlerine göre akıllı eşleştirmeler yapar.

🚀 Öne Çıkan Özellikler
Akıllı Öneri Algoritması: Kullanıcının yüksek puan (4+) verdiği alt türleri ve yazar gruplarını önceliklendirerek, rastgele bir listeden öte kişiselleştirilmiş bir deneyim sunar.

Veri Kalıcılığı: Okunma durumları ve verilen puanlar kullanici_verileri.txt dosyasına kaydedilir. Program her açıldığında kaldığınız yerden devam eder.

Dinamik Veri Yönetimi: 150 adet kitap, yazar, tür ve alt tür verisi bellek üzerinde dinamik olarak yönetilir.

🛠 Teknik Detaylar
🔗 Proje, bellek verimliliği ve düşük seviyeli programlama yeteneklerini sergilemek amacıyla şu tekniklerle geliştirilmiştir:

Dinamik Bellek Yönetimi: Bellek kullanımı, programın başında calloc ile ayrılır ve sonunda free ile temizlenir. Bu, statik dizi kısıtlamalarını aşarak bellek sızıntısını önler.

Paralel Diziler & İndeksleme: Kitap özellikleri (isim, yazar, tür, puan) birbiriyle uyumlu paralel dizilerde tutulur ve merkezi bir indeksleme mantığıyla yönetilir.

Pointer Manipülasyonu: <string.h> gibi hazır kütüphanelerin sunduğu fonksiyonlar (karşılaştırma, kopyalama), pointer aritmetiği kullanılarak özelleştirilmiş fonksiyonlar (esitMi, kopyala) ile manuel olarak yazılmıştır.

Hiyerarşik Öneri Filtreleme: Öneriler şu sırayla taranır: Favori Alt Tür > Sevilen Yazar Grubu > Kategorik Rastgele.

📁 Dosya Yapısı ve Veri Kayıt Formatı
Program, dosya okuma/yazma işlemlerinde veri bütünlüğünü korumak için boşlukları ( ) alt tire (_) ile değiştirir. kullanici_verileri.txt içeriği şu şekildedir:

Suc_ve_Ceza 1 4.5  <-- [ Kitap Adı (Formatlı) | Okundu Bilgisi (0/1) | Puan ]
Anna_Karenina 0 0.0
Sefiller 1 5.0
