const int kontakPin = 4;
const int sarjPin = 3;
const int ciftKontakCikis = 2;


// =====================================================
// SÜRELER
// =====================================================

const unsigned long SINYAL_DOGRULAMA_SURESI = 100;  // 100 ms
const unsigned long PRESARJ_SURESI = 3000;          // 3 saniye


// =====================================================
// KONTAK
// =====================================================

bool kontakAcikMi = false;       // Onaylanmış kontak durumu
bool hamKontak = false;          // Anlık okunan kontak durumu
bool oncekiHamKontak = false;

unsigned long kontakDegisimZamani = 0;


// =====================================================
// ŞARJ
// =====================================================

bool sarjOluyorMu = false;       // Onaylanmış şarj durumu
bool hamSarj = false;
bool oncekiHamSarj = false;

unsigned long sarjDegisimZamani = 0;


// =====================================================
// PREŞARJ
// =====================================================

bool presarjAktif = false;
unsigned long presarjBaslangic = 0;


// =====================================================
// PREŞARJ BAŞLAT
// =====================================================

void presarjBaslat()
{
    digitalWrite(ciftKontakCikis, HIGH);

    presarjAktif = true;
    presarjBaslangic = millis();

    Serial.println("PRESARJ BASLADI");
}


// =====================================================
// PREŞARJ BİTİR
// =====================================================

void presarjBitir()
{
    digitalWrite(ciftKontakCikis, LOW);

    presarjAktif = false;

    Serial.println("PRESARJ TAMAMLANDI");
}


// =====================================================
// KONTAK KONTROLÜ
// =====================================================

void kontakKontrol()
{
    hamKontak = digitalRead(kontakPin);


    // ---------------------------------------------
    // Ham sinyal değişti
    // ---------------------------------------------

    if (hamKontak != oncekiHamKontak)
    {
        kontakDegisimZamani = millis();

        oncekiHamKontak = hamKontak;
    }


    // ---------------------------------------------
    // 100 ms boyunca değişmeden kaldı mı?
    // ---------------------------------------------

    if ((millis() - kontakDegisimZamani >= SINYAL_DOGRULAMA_SURESI) &&
        (kontakAcikMi != hamKontak))
    {
        // Artık bu değişimi gerçek kabul ediyoruz
        bool eskiKontak = kontakAcikMi;

        kontakAcikMi = hamKontak;


        Serial.print("KONTAK ONAYLANDI: ");
        Serial.println(kontakAcikMi);


        // =========================================
        // 0 -> 1
        // KONTAK AÇILDI
        // =========================================

        if (!eskiKontak && kontakAcikMi)
        {
            Serial.println("KONTAK ACILDI");


            // Şarj edilmiyorsa preşarj başlat
            if (!sarjOluyorMu)
            {
                presarjBaslat();
            }
        }


        // =========================================
        // 1 -> 0
        // KONTAK KAPANDI
        // =========================================

        else if (eskiKontak && !kontakAcikMi)
        {
            Serial.println("KONTAK KAPANDI");


            // Güvenlik amacıyla preşarjı kes
            digitalWrite(ciftKontakCikis, LOW);

            presarjAktif = false;
        }
    }
}


// =====================================================
// ŞARJ KONTROLÜ
// =====================================================

void sarjKontrol()
{
    hamSarj = digitalRead(sarjPin);


    // ---------------------------------------------
    // Ham sinyal değişti
    // ---------------------------------------------

    if (hamSarj != oncekiHamSarj)
    {
        sarjDegisimZamani = millis();

        oncekiHamSarj = hamSarj;
    }


    // ---------------------------------------------
    // 100 ms boyunca değişmeden kaldı mı?
    // ---------------------------------------------

    if ((millis() - sarjDegisimZamani >= SINYAL_DOGRULAMA_SURESI) &&
        (sarjOluyorMu != hamSarj))
    {
        sarjOluyorMu = hamSarj;


        Serial.print("SARJ DURUMU ONAYLANDI: ");
        Serial.println(sarjOluyorMu);


        // =========================================
        // ŞARJ BAŞLADI
        // =========================================

        if (sarjOluyorMu)
        {
            // Şarj sırasında preşarj aktif olmamalı
            digitalWrite(ciftKontakCikis, LOW);

            presarjAktif = false;

            Serial.println("SARJ BASLADI - PRESARJ KAPATILDI");
        }
    }
}


// =====================================================
// SETUP
// =====================================================

void setup()
{
    pinMode(kontakPin, INPUT);
    pinMode(sarjPin, INPUT);

    pinMode(ciftKontakCikis, OUTPUT);

    // Güvenli başlangıç
    digitalWrite(ciftKontakCikis, LOW);

    Serial.begin(9600);

    delay(100);


    // =================================================
    // İLK HAM DURUMLARI OKU
    // =================================================

    hamKontak = digitalRead(kontakPin);
    oncekiHamKontak = hamKontak;

    hamSarj = digitalRead(sarjPin);
    oncekiHamSarj = hamSarj;


    // 100 ms doğrulama sayaçlarını başlat
    kontakDegisimZamani = millis();
    sarjDegisimZamani = millis();


    Serial.println("SISTEM BASLADI");
}


// =====================================================
// LOOP
// =====================================================

void loop()
{
    // Girişleri filtrele
    kontakKontrol();
    sarjKontrol();


    // =================================================
    // PREŞARJ ZAMANLAYICISI
    // =================================================

    if (presarjAktif)
    {
        if (millis() - presarjBaslangic >= PRESARJ_SURESI)
        {
            presarjBitir();
        }
    }
}
