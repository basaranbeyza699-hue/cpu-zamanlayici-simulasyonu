# CPU Süreç Zamanlayıcı Simülasyonu

**Ders:** Algoritma ve Programlama  
**Geliştirici:** Beyza Başaran  
**Dil:** C (`<stdio.h>`)

## Proje Hakkında
Bu proje, tek çekirdekli bir işletim sisteminin CPU zamanlayıcısını (scheduler) C dilinde simüle eder. Kullanıcıdan süreç sayısını, her sürecin geliş zamanı ve CPU süresini, ayrıca Round Robin algoritması için zaman dilimi (`quantum`) değerini tek seferde okur; aynı veri seti üzerinde üç farklı zamanlama algoritmasını çalıştırarak sonuçları karşılaştırır.

## Simüle Edilen Algoritmalar
1. **FCFS (First Come First Served):** Süreçleri geliş zamanına göre (eşitlikte süreç numarasına göre) kesintisiz olarak çalıştırır.
2. **SJF (Shortest Job First - Kesintisiz):** O ana kadar gelmiş ve tamamlanmamış süreçler arasından CPU süresi en kısa olanı (eşitlikte erken geliş zamanı, sonra küçük süreç numarası) seçip sonuna kadar çalıştırır.
3. **Round Robin (Tur Tabanlı):** Süreçleri `P1, P2, ..., Pn` sırasıyla dairesel olarak dolaşır ve uygun süreçleri en fazla `quantum` süresi kadar çalıştırır.

## Teknik Kurallar ve Kısıtlar
- Yalnızca standart giriş/çıkış kütüphanesi (`#include <stdio.h>`) kullanılmıştır.
- `struct`, `malloc`/`free` ve harici global değişkenler kullanılmamıştır; veriler **paralel diziler** ile yönetilmektedir.
- Her algoritma çalıştırılmadan önce sayaçlar ve sonuç dizileri sıfırlanır.
- Gantt şeması satır başına en fazla 6 blok olacak şekilde yazdırılır ve bağlam değişimi (context switch) sayısı kurallara uygun hesaplanır.

## Derleme ve Çalıştırma
```bash
gcc main77.c -o cpu_zamanlayici
./cpu_zamanlayici
