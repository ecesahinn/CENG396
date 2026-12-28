# P13 - Wireless Sensor Network Health Monitor

Kablosuz sensör düğümlerinden gelen pil, sinyal ve paket verilerini CSV dosyasından okuyup her düğümün durumunu ve her turda ağın sağlıklı olup olmadığını raporlayan bir komut satırı programı. Grup 13'ün dönem projesi.

## Derleme ve çalıştırma

```bash
make
./wsn_monitor input.csv output.txt
```

Örnek dosyayla denemek için:

```bash
./wsn_monitor sample_input.csv output.txt
```

Program, ilk satırdaki altı sütunun adını ve sırasını denetler. Düğüm adları 1–15 UTF-8 karakteri içerebilir. En fazla 1.000 kayıt okunur. Hatalı bir kayıt bulunursa program `ERROR: invalid record at line N` yazar ve sıfırdan farklı bir kodla çıkar. Bu durumda rapor dosyası oluşturulmaz.

## Dosyalar

| Dosya | İçerik |
|-------|--------|
| `common.h` | Ortak sabitler, `Record` ve `RoundResult` yapıları |
| `input.c / input.h` | Modül 1: CSV okuma ve doğrulama |
| `analysis.c / analysis.h` | Modül 2: Pil % ve paket kaybı hesapları |
| `control.c / control.h` | Modül 3: Düğüm durumu ve tur sonuçları |
| `report.c / report.h` | Modül 4: Çıktı dosyası ve özet |
| `main.c` | Modülleri sırayla çağırır |
| `Makefile` | `wsn_monitor` programını derler |
| `sample_input.csv` | Hocanın verdiği örnek giriş (değiştirilmedi) |

## Giriş formatı

İlk satır başlıktır, sonraki her satır bir ölçümdür:

```
round,node,battery_V,rssi_dBm,sent,received
1,N1,4.10,-62,100,98
```

## Ekip ve görevler

| Modül | Lider | Geliştirme | Test | Entegrasyon |
|---|---|---|---|---|
| M1 | Ayşe | Şule | Aynur | Ece |
| M2 | Şule | Ayşe | Ece | Aynur |
| M3 | Aynur | Ece | Ayşe | Şule |
| M4 | Ece | Aynur | Şule | Ayşe |

## Testler

Programı derlemek için GCC ve GNU Make gerekir. `make test` ayrıca Python 3.8 veya üzerini kullanır. Gerekirse `make test PYTHON=python3` komutuyla yorumlayıcıyı seçebilirsiniz.

```sh
make
make test
```

Windows PowerShell üzerinden örnek çalıştırma

```powershell
.\wsn_monitor.exe tests/sample_input.csv output.txt
Get-Content output.txt -Tail 6
```

Örnek dosyada 20 kayıt ve 5 tur bulunur. Toplam paket kaybı %13,20'dir. 4. ve 5. turlarda alarm oluşur. Giriş ve çıkış yollarını farklı seçin. Hata durumunda önceki çıktı dosyası yerinde kalabilir.

42 kontrolün 18'i tam raporu, 19'u geçersiz verileri, 2'si kapasiteyi ve 3'ü komut satırı ile dosya hatalarını sınar. Kök dizindeki örnek, mevcut çalıştırma komutları için korunmuştur. Aynı örnek ve ek senaryolar [tests](tests/) klasöründedir.

## Proje belgeleri

- [Proje paketi](Project13.zip) tüm kaynak dosyalarını, testleri ve belgeleri içerir. GitHub için hazırlanan raporda öğrenci numaraları yer almaz.
- [Final raporu](Final_Report.pdf) ve [sunum](Presentation.pdf) yanında [konuşmacı notları bulunan PowerPoint sürümü](Presentation.pptx) de mevcuttur.
- [Test dosyaları ve beklenen sonuçlar](Test_Files.pdf)
- [Doğrulama matrisi](Verification_Matrix.md) · [PDF](Verification_Matrix.pdf)
- [Hata günlüğü](Defect_Log.md) · [PDF](Defect_Log.pdf)
- [Görev dağılımı](Contribution_Record.md) · [PDF](Contribution_Record.pdf)
