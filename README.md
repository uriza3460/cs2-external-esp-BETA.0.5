# 🕹️ CS2 External ESP | Yeniden Doğuş

Counter-Strike 2 için sade ama güçlü bir harici ESP. Yıllar süren geliştirmenin ardından kod tabanı baştan sona elden geçirildi: yeniden tasarlanan arayüz, gözle görülür performans artışı, hayatı kolaylaştıran yeni özellikler ve oyun güncellemelerinde ayakta kalmanı sağlayan otomatik offset tarama sistemi artık hazır.

## Tanıtım

> Tanıtım videosunu izlemek için aşağıdaki görsele tıkla

[![cs2esp](.github/showcase.png)](https://youtu.be/3WHHLUyHyzA)

## 🌳 Kolay Kullanım

- [**Releases**](https://github.com/IMXNOOBX/cs2-external-esp/releases) sekmesinden indirebilir ya da [geliştirici talimatlarını](#-geliştirici-talimatları) izleyerek **kendin derleyebilirsin**.
- Oyunu ve `cs2-external-esp.exe` dosyasını aç. Hepsi bu kadar!
- Projeyi beğendiysen depoya **yıldız** bırakmayı unutma! ⭐⭐⭐

> Uygulama açılışta çöküyorsa en güncel [Windows Visual C++ yeniden dağıtılabilir paketleri](https://learn.microsoft.com/en-us/cpp/windows/latest-supported-vc-redist?view=msvc-170#latest-supported-redistributable-version) eksik olabilir. Sistemine uygun olanı kur:
>
> - [64-bit Windows](https://aka.ms/vc14/vc_redist.x64.exe) *çoğu modern sistem için*
> - [32-bit](https://aka.ms/vc14/vc_redist.x86.exe) *eski cihazlar için*


> [!IMPORTANT]
> Oyunun **tam ekran pencereli (borderless)** modda olduğundan emin ol❗

## 💡 Önemli Notlar

> Bu proje öğrenme amacıyla *"olduğu gibi"* sunulur. Geliştiriciler ve katkıda bulunanlar hiçbir garanti vermez ve sorumluluk kabul etmez. Kullanım tamamen kendi riskindedir. Eylemlerinden yalnızca sen sorumlusun.

* **Tespit Durumu:** Bu proje yalnızca tek oyunculu kullanım için tasarlanmıştır. Bununla birlikte diğer modlar için bugüne kadar ban bildirimi gelmedi.
* **Antivirüs Uyarıları:** Başka süreçlerin belleğine eriştiği için bu yazılım davranış olarak zararlı yazılıma benzeyebilir ve antivirüs programlarınca sık sık işaretlenir. Kaynak kodu okuyup [geliştirici talimatlarını](#-geliştirici-talimatları) izleyerek kendin derlemeni şiddetle öneririm. Sunulan tüm binary dosyalar, depodaki kaynak koddan [GitHub workflow'u](.github/workflows/auto_build.yml) ile derlenir.

## 🕹️ Önceki Sürümler

> Proje şimdiye kadar **3 kez** baştan yazıldı ve şu anki sürüm üçüncüsü!

* [Discord Overlay (2023)](https://github.com/IMXNOOBX/cs2-external-esp/tree/discord-overlay) hepsinin ilki ve en **sadesi**. Öğrenmeye başlamak için birebir.
* [Gdi Overlay (2023-2025)](https://github.com/IMXNOOBX/cs2-external-esp/tree/gdi-overlay) otomatik offset güncelleme ve yapılandırma desteğiyle gelen **geliştirilmiş sürüm**.
* [Modern Sürüm (Bugün)](https://github.com/IMXNOOBX/cs2-external-esp/tree/main) tıklanabilir arayüz, otomatik offset tarama ve daha fazlasıyla **en güncel sürüm**!

## 📘 Geliştirici Talimatları

> - Proje şu konumlarda yansıtılıyor (mirror):
>	 - **GitHub**: [*github.com/IMXNOOBX/cs2-external-esp*](https://github.com/IMXNOOBX/cs2-external-esp) (ana)
> 	 - **GitLab**: [*gitlab.com/IMXNOOBX/cs2-external-esp*](https://gitlab.com/IMXNOOBX/cs2-external-esp) (yansı)
>	 - **CodeBerg**: [*codeberg.org/IMXNOOBX/cs2-external-esp*](https://codeberg.org/IMXNOOBX/cs2-external-esp) (yansı)

1. Depoyu klonla. Bağımlılıkların da inmesi için aşağıdaki komutu aynen kullan:

```sh
git clone --recursive https://github.com/IMXNOOBX/cs2-external-esp
```

* Depoyu alt modüller (submodule) eklenmeden önce klonladıysan şu komutu çalıştır: `git submodule update --init --recursive`

2. Uygulamayı **Visual Studio 2026** ile derle.
	- Derleme: **`x64 - Release`**

3. Binary dosyanı `<mimari>/<yapılandırma>` klasöründe bul, örn. `x64/Release`.

## 💫 Teşekkürler

* Projeyi daha iyi hale getiren tüm [katkıda bulunanlara](https://github.com/IMXNOOBX/cs2-external-esp/graphs/contributors)!
* [**a2x**](https://github.com/a2x), [offset dumper](https://github.com/a2x/cs2-dumper) aracı ve aralıksız güncellemeleri için!

## 🔖 Lisans ve Telif Hakkı

Bu proje [**CC BY-NC 4.0**](https://creativecommons.org/licenses/by-nc/4.0/) lisansı altındadır.

```diff
+ Şunları yapmakta özgürsün:
	• Paylaşmak: Materyali her türlü ortamda ve biçimde kopyalayıp yeniden dağıtabilirsin.
	• Uyarlamak: Materyali dönüştürebilir, geliştirebilir ve üzerine inşa edebilirsin.
+ Şu koşullarla:
	• Atıf: Uygun şekilde kaynak göstermeli, orijinal depoya bağlantı vermeli ve değişiklik yaptıysan belirtmelisin.
	• Ticari Olmayan: Materyali ticari amaçla kullanamazsın.
- Şunları yapman yasak:
	• Satmak: Bu lisans, orijinal veya değiştirilmiş materyalin ticari amaçla satılmasını yasaklar.
	• Alt lisanslamak: Bu lisans, orijinal veya değiştirilmiş materyalin alt lisanslanmasını yasaklar.
```

### ©️ Telif Hakkı
Bu projenin içeriği ©️ [IMXNOOBX](https://github.com/IMXNOOBX) ve ilgili katkıda bulunanlara aittir. Ayrıntılar için [LICENSE.md](LICENSE) dosyasına bak.

> Bu README, orijinal İngilizce metnin Türkçe çevirisi ve uyarlamasıdır. Orijinal depo: [IMXNOOBX/cs2-external-esp](https://github.com/IMXNOOBX/cs2-external-esp)
