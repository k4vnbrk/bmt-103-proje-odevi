#include <stdio.h>
//Öğrenci structımızı tanımlıyoruz.
struct Ogrenci {
    char ad[21];
    char soyad[21];
    float ortalama;
};

int main() {
    struct Ogrenci ogrenciler[100];//100 Öğrencilik bir struct tanımlıyoruz
    FILE *f = fopen("ogrenci.txt", "r");//Dosyamızı açıyoruz
    if (f == NULL) {
        perror("Dosya acilamadi");
        return 1;
    }
    /*fscanf(f, "%20s %20s %f",ad,soyad, &ort);
    printf("Ad: %s Soyad: %s Ortalama: %.2f\n", ad,soyad,ort);
    */
    //20+1+20+1+3+1+3+1+3+1
    char satir[64];
    int k=0;
    while (fgets(satir,64,f)) {// NULL döndürdüğünde dosya bitmiştir döngüden çıkılır.
        if (satir[0]=='\n' || satir[0]=='\0') {//Olası boş satırlar için kotrol
            continue;
        }
        char notlar[4];
        int uzunluk = 0;

        // Satırın baştan sona kadar kaç karakter olduğunu sayar
        while (satir[uzunluk] != '\0' && satir[uzunluk] != '\n') {
            uzunluk++;
        }
        //Sondan başlayıp 3 boşluk geri giderek notların başladığı indexi bul
        int boslukSayisi = 0;
        int notBaslangic = uzunluk - 1;
        while (notBaslangic >= 0 && boslukSayisi < 3 ) {
            if (satir[notBaslangic] == ' ')
                boslukSayisi++;
            notBaslangic--;
        }
        //Soyadın başladığı yeri bul
        int soyadBaslangic = notBaslangic;
        while (soyadBaslangic >= 0 && satir[soyadBaslangic] != ' ' ) {
            soyadBaslangic--;
        }
        int j , slash=0;
        //0'dan soyadın başladığı boşluğa kadar olan her şey ad olur
        for (j = 0 ; slash < soyadBaslangic ; j++ ) {
            ogrenciler[k].ad[j] = satir[slash];
            slash++;
        }
        ogrenciler[k].ad[j] = '\0';
        slash++;//Boşluğu atlar

        for (j = 0; slash <= notBaslangic; j++ ) {
            ogrenciler[k].soyad[j] = satir[slash];
            slash++;
        }
        ogrenciler[k].soyad[j] = '\0';
        slash++;//Boşluğu atlar

        for (j=0; satir[slash] != ' '; j++) {
            notlar[j] = satir[slash];
            slash++;
        }
        float not[3];// Her bir not direkt floata dönüştürülüyor
        not[0]=notlar[0]-'0'+(notlar[2]-'0')/10.0;
        slash++;
        for (j=0; satir[slash] != ' '; j++) {
            notlar[j] = satir[slash];
            slash++;
        }
        not[1]=notlar[0]-'0'+(notlar[2]-'0')/10.0;
        slash++;
        for (j=0; satir[slash] != '\n' && satir[slash] != '\0'; j++) {
            notlar[j] = satir[slash];
            slash++;
        }
        not[2]=notlar[0]-'0'+(notlar[2]-'0')/10.0;
        float toplam=0;
        for (int i=0; i<3; i++) {
                toplam+=not[i];
        }
        ogrenciler[k].ortalama=toplam/3.0;
        k++;

    }
    if (k == 0) {
        printf("Dosyada gecerli ogrenci bulunamadi"); fclose(f);
        return 1;
    }

    //Sınıf Ortalaması hesaplanıyor
    float ort=0;
    for (int i=0; i<k; i++) {
        ort+=ogrenciler[i].ortalama;
    }
    ort=ort/k;
    fclose(f);//Okunan dosya kapatılıyor
    //YAZMA
    FILE *h = fopen("tekrar.txt", "w");//Yazılacak dosya açılıyor
    if (h == NULL) {
        perror("Dosya olusturulamadi"); return 1;
    }
    for (int i=0; i<k; i++) {//Ortalamanın altındaki öğrenciler dosyaya yazılıyor
        if (ogrenciler[i].ortalama<ort) {
            fprintf(h, "%s %s %.3f\n", ogrenciler[i].ad, ogrenciler[i].soyad, ogrenciler[i].ortalama);
        }
    }
    printf("Sinif Ortalamasi: %.3f\n", ort);
    fclose(h);//Yazılan dosya kapatılıyor
    return 0;
}
