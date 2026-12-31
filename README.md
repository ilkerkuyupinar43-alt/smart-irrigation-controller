# Hata Korumalı Akıllı Sulama Kontrolcüsü (v1.0)

Arduino Uno ve Wokwi simülatörü üzerinde geliştirilmiş, güvenlik öncelikli bir sulama kontrol sistemi prototipidir. Temel amacı yalnızca toprak kuruduğunda sulama başlatmak değil; susuz pompa çalışmasını, motorun eşik değerde sık açılıp kapanmasını ve sensör/boru arızalarında kontrolsüz su akışını engelleyen deterministik bir kontrol mantığı kurmaktır.

## Devre Şeması

![Devre Görüntüsü](IMG_20261231_223719.png)

## Kontrol Mantığı ve Öncelik Sırası

Sistem her döngüde kararları yüksekten düşüğe aşağıdaki öncelik sırasıyla verir:

1. **Arıza Kilidi (En Yüksek Öncelik):** Pompa `millis()` sayacıyla kesintisiz **10 saniye** boyunca çalışmasına rağmen toprak nemi hedefe ulaşmazsa (boru patlağı veya sensör arızası varsayımı) pompa kapatılır, kırmızı LED ve buzzer devreye girer. Sistem, manuel **Reset** butonuna basılana kadar kilitli kalır.
2. **Su Deposu Kilidi:** Depo boş butonu basılıysa toprak kuru olsa bile pompa çalıştırılmaz.
3. **Histerezis (Ölü Bant) Kontrolü:**
   * Nem `< 300` olduğunda sulama başlar.
   * Nem `> 600` olduğunda sulama durur.
   * `300 – 600` aralığında sistem mevcut durumunu korur; böylece motor eşik değer etrafında sürekli açılıp kapanmaz.
4. **Canlı Durum İzleme:** Seri Monitör (9600 baud) üzerinden her 1 saniyede bir anlık nem değeri ve sistem durumu (`BEKLEME`, `SULAMA ACIK`, `DEPO BOS`, `ARIZA KILIDI`) raporlanır.

## Pin Bağlantı Tablosu

| Bileşen (Wokwi) | Gerçek Sahadaki Karşılığı | Arduino Pini | Mod / Not |
|---|---|---|---|
| Potansiyometre | Toprak nem sensörü | `A0` | Analog giriş (`0–1023`) |
| Pushbutton (1) | Su deposu şamandırası | `D2` | `INPUT_PULLUP` (`LOW` = depo boş) |
| Pushbutton (2) | Manuel arıza sıfırlama (Reset) | `D4` | `INPUT_PULLUP` (`LOW` = sıfırla) |
| Yeşil LED + Direnç | Röle + su pompası | `D8` | Dijital çıkış |
| Buzzer | Arıza ikaz sireni | `D9` | `1000 Hz` sesli uyarı |
| Kırmızı LED + Direnç | Pano arıza lambası | `D10` | Dijital çıkış |

## v1.0 Sınırları ve Sonraki Adımlar

* Test süresini kısaltmak amacıyla zaman aşımı **10 saniye** olarak ayarlanmıştır; gerçek saha kullanımında dakika/saat ölçeğine çekilmelidir.
* Gerçek nem sensörlerindeki anlık dalgalanmaları bastırmak için çoklu ölçüm ortalaması ve sıcaklık tabanlı sulama kısıtı (ör. DHT22) bir sonraki sürümde eklenebilir.
