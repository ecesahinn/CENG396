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

Hatalı bir kayıt bulunursa program `ERROR: invalid record at line N` yazar ve sıfırdan farklı bir kodla çıkar. Bu durumda rapor dosyası oluşturulmaz.

## Dosyalar

| Dosya | İçerik |
|-------|--------|
| `common.h` | Ortak sabitler ve `Record` ve `RoundResult` yapısı |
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

GCC ve GNU Make ile derledikten sonra Python 3.8 veya üzeriyle testleri çalıştırın. Python yalnızca testler için gereklidir.

```sh
make
python run_tests.py
```

Windows PowerShell üzerinden örnek çalıştırma

```powershell
.\wsn_monitor.exe tests/sample_input.csv output.txt
Get-Content output.txt -Tail 6
```

Örnek dosyada 20 kayıt ve 5 tur bulunur. Toplam paket kaybı %13,20'dir. 4. ve 5. turlarda alarm oluşur. Giriş ve çıkış yollarını farklı seçin. Hata durumunda önceki çıktı dosyası yerinde kalabilir.

38 kontrolün 17'si tam raporu, 16'sı geçersiz verileri, 2'si kapasiteyi ve 3'ü komut satırı ile dosya hatalarını sınar. Kök dizindeki örnek, mevcut çalıştırma komutları için korunmuştur. Aynı örnek ve ek senaryolar [tests](tests/) klasöründedir.

## Proje belgeleri

- [Final raporu](Final_Report.pdf) ve [sunum](Presentation.pdf)
- [Doğrulama matrisi](Verification_Matrix.md) ve [hata günlüğü](Defect_Log.md)
- [Görev dağılımı](Contribution_Record.md)
