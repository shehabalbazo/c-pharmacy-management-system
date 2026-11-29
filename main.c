#include <stdio.h>
#include <stdlib.h>

typedef struct ilac
{
    int barkod;
    char ilacAdi[20];
    char ureticiFirma[20];
    int adet;
    float fiyat;
} Ilac;

typedef struct satis
{
    int barkod;
    int adet;
    float fiyat;
} Satis;

void ilac_kaydi_ekleme(Ilac **ilacListesi, int *ilacSayisi)
{
    (*ilacSayisi)++;
    *ilacListesi = realloc(*ilacListesi, (*ilacSayisi) * sizeof(Ilac));

    Ilac *deva = &((*ilacListesi)[*ilacSayisi - 1]);

    printf("\n***ILAC KAYIT EKRANI***\n\n");

    printf("Ilac'in Barkodu Giriniz: ");
    scanf("%d", &(deva->barkod));
    printf("Ilac'in Adini Giriniz: ");
    scanf("%s", deva->ilacAdi);
    printf("Ilac'in Urettigi Firma Adi Giriniz: ");
    scanf("%s", deva->ureticiFirma);
    printf("Ilac'in Adedi (KUTU SAYISI) Giriniz: ");
    scanf("%d", &(deva->adet));
    printf("Ilac'in Fiyati Giriniz: ");
    scanf("%f", &(deva->fiyat));

    printf("\nIlac Kayit Ekleme Basarili.\n\n");
}

void ilac_kaydi_listeleme(Ilac *ilacListesi, int ilacSayisi)
{
    printf("\n***ILAC LISTELEME EKRANI***\n\n");

    if (ilacSayisi == 0)
    {
        printf("Ilac kaydi bulunamadi. Liste bos.\n");
    }
    else
    {
        printf("BARKOD NO   ILAC ADI    FIRMA ADI   ADET(KUTU)  FIYAT(TL)\n");
        printf("-----------------------------------------------------------\n");

        for (int i = 0; i < ilacSayisi; i++)
        {
            printf("%d        %s          %s           %d              %.2f\n", ilacListesi[i].barkod, ilacListesi[i].ilacAdi, ilacListesi[i].ureticiFirma, ilacListesi[i].adet, ilacListesi[i].fiyat);
            printf("-----------------------------------------------------------\n");
        }
    }
}

void ilac_kaydi_guncelle(Ilac *ilacListesi, int ilacSayisi)
{
    printf("\n***ILAC GUNCELLEME EKRANI***\n\n");

    int guncellenecekBarkod;
    printf("Guncellemek Istediginiz Ilac'in Barkodunu Giriniz: ");
    scanf("%d", &guncellenecekBarkod);

    for (int i = 0; i < ilacSayisi; i++)
    {
        if (ilacListesi[i].barkod == guncellenecekBarkod)
        {
            printf("Ilac'tan Eklemek Istediginiz Adedi Giriniz: ");
            scanf("%d", &(ilacListesi[i].adet));
            printf("Ilac'in Yeni Fiyatini Giriniz: ");
            scanf("%f", &(ilacListesi[i].fiyat));

            printf("\nIlac Kayit Guncelleme Basarili.\n\n");
            return;
        }
    }

    printf("\n%d Barkodlu ilac bulunamadi!\n\a", guncellenecekBarkod);
}

void ilac_kaydi_silme(Ilac *ilacListesi, int *ilacSayisi)
{
    printf("\n***ILAC SILME EKRANI***\n\n");

    int silinecekBarkod;
    printf("Silmek Istediginiz Ilac'in Barkodunu Giriniz: ");
    scanf("%d", &silinecekBarkod);

    int silinecekIndex = -1;
    for (int i = 0; i < *ilacSayisi; i++)
    {
        if (ilacListesi[i].barkod == silinecekBarkod)
        {
            silinecekIndex = i;
            break;
        }
    }

    if (silinecekIndex != -1)
    {
        for (int j = silinecekIndex; j < *ilacSayisi - 1; j++)
        {
            ilacListesi[j] = ilacListesi[j + 1];
        }

        (*ilacSayisi)--;

        printf("\nIlac Kayit Silme Basarili.\n\n");
    }
    else
    {
        printf("\n%d Barkodlu Ýlac Bulunamadi !\n\a", silinecekBarkod);
    }
}

void ilac_satis_yap(Ilac *ilacListesi, int ilacSayisi, Satis **satisListesi, int *satisSayisi)
{
    printf("\n***ILAC SATIS EKRANI***\n\n");

    int satilanBarkod;
    printf("Satacaginiz Ilac'in Barkodu Giriniz: ");
    scanf("%d", &satilanBarkod);

    for (int i = 0; i < ilacSayisi; i++)
    {
        if (ilacListesi[i].barkod == satilanBarkod)
        {
            *satisListesi = realloc(*satisListesi, (*satisSayisi + 1) * sizeof(Satis));


            (*satisListesi)[*satisSayisi].barkod = ilacListesi[i].barkod;
            printf("Istenilen Adet : ");
            scanf("%d", &((*satisListesi)[*satisSayisi].adet));

            (*satisListesi)[*satisSayisi].fiyat = ilacListesi[i].fiyat * (*satisListesi)[*satisSayisi].adet;

            (*satisSayisi)++;

            printf("\nIlac Satis Basarili.\n\n");
            return;
        }
    }

    printf("\n%d Barkodlu Ilac Bulunamadi !\n\n\a", satilanBarkod);
}

void ilac_satis_raporu(Satis *satisListesi, int satisSayisi)
{
    printf("\n***ILAC SATIS RAPORU***\n\n");

    if (satisSayisi == 0)
    {
        printf("Henuz Yapilan Bir Satis Yok !\n\n");
    }
    else
    {
        printf("BARKOD NO   SATIS ADETI   TOPLAM FIYAT(TL)\n");
        for (int i = 0; i < satisSayisi; i++)
        {
            printf("-----------------------------------------------------------\n");
            printf("%d           %d             %.2f\n", satisListesi[i].barkod, satisListesi[i].adet, satisListesi[i].fiyat);
            printf("-----------------------------------------------------------\n");
        }
    }
}

int main()
{
    int secim = -1;
    Ilac *ilacListesi = NULL;
    int ilacSayisi = 0;

    Satis *satisListesi = NULL;
    int satisSayisi = 0;

    while (secim != 0)
    {
        printf("=====* SECIM LISTESI *=====\n\n");
        printf("    1. Ilac Satis Yapma.\n");
        printf("    2. Ilac Kaydi Ekleme.\n");
        printf("    3. Ilac Kaydi Guncelleme.\n");
        printf("    4. Ilac Kaydi Silme.\n");
        printf("    5. Ilac Kaydi Listeleme.\n");
        printf("    6. Ilac Satis Raporu.\n");
        printf("    0. Programi Sonlandir.\n");
        printf("\n    Seciminiz: ");
        scanf("%d", &secim);

        switch (secim)
        {
        case 1:
            ilac_satis_yap(ilacListesi, ilacSayisi, &satisListesi, &satisSayisi);
            break;

        case 2:
            ilac_kaydi_ekleme(&ilacListesi, &ilacSayisi);
            break;

        case 3:
            ilac_kaydi_guncelle(ilacListesi, ilacSayisi);
            break;

        case 4:
            ilac_kaydi_silme(ilacListesi, &ilacSayisi);
            break;

        case 5:
            ilac_kaydi_listeleme(ilacListesi, ilacSayisi);
            break;

        case 6:
            ilac_satis_raporu(satisListesi, satisSayisi);
            break;

        case 0:
            break;

        default:
            printf("\n    Hatali Secim Yaptiniz!\n\n");
        }
    }

    free(ilacListesi);
    free(satisListesi);

    return 0;
}
