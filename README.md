# Isıl Deney Simülasyonu

Bursa Teknik Üniversitesi - Algoritmalar ve Programlama dönem ödevi.
Bir malzeme mühendisinin laboratuvarda sekiz malzeme üzerinde yaptığı
ısıl deneyleri simüle eden, yalnızca C ile yazılmış konsol programı.

**Öğrenci:** Ceren Tunca 

## Özellikler

- 9 deney: ısı miktarı, sıcaklık değişimi, kütle ölçümü, ısı sığası,
  boyca uzama, hacimce genleşme, ısı iletimi, ısıtıcı süresi, ısıl denge
- Her deney 8 malzeme için hesaplanır, en yüksek ve en düşük malzeme yazılır
- "Deney tutanağı" biçiminde, birimli ve hizalı çıktı
- Hatalı girişe karşı doğrulama (negatif değer, sıfıra bölme, menü dışı seçim)
- `struct` yok; malzeme verileri paralel dizilerde, erişim pointer aritmetiğiyle
- Sonuç dizisi `malloc` ile ayrılır, `free` ile serbest bırakılır

## Derleme ve çalıştırma

```
gcc -std=c99 -Wall isil_deney.c -o isil_deney
./isil_deney
```

Windows'ta çalıştırmak için `isil_deney.exe` yazın.

## Örnek çıktı (Deney 1: m = 1 kg, ΔT = 10 °C)

```
Alüminyum   : Q = 9000.00 J
Bakır       : Q = 3850.00 J
...
En yüksek : Alüminyum (9000.00 J)
En düşük  : Kurşun (1280.00 J)
```

## Dosyalar

- `isil_deney.c`: kaynak kod
