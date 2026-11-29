#include <stdio.h>

#define MAX_SUREC 20
#define MAX_BLOK 200

/*
 * Yazan: Beyza Basaran
 * Gorev: Kullanicidan surec sayisini, her surecin gelis ve CPU suresini
 *        ve Round Robin icin zaman dilimini tek seferde okur.
 */
void verileri_oku(int *n, int pid[], int gelis[], int cpu[], int *quantum) {
    int i;
    printf("Surec sayisi: ");
    scanf("%d", n);
    for (i = 0; i < *n; i++) {
        pid[i] = i + 1;
        printf("P%d gelis ve CPU suresi: ", pid[i]);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }
    printf("Round Robin zaman dilimi (quantum): ");
    scanf("%d", quantum);
}

/*
 * Yazan: Beyza Basaran
 * Gorev: Her algoritma oncesi gecici dizileri ve sayaclari sifirlar.
 */
void sistemi_sifirla(int n, int bitis[], int donus[], int bekleme[],
                     int *gantt_adet, int *baglam_degisimi, int *son_pid) {
    int i;
    for (i = 0; i < n; i++) {
        bitis[i] = 0;
        donus[i] = 0;
        bekleme[i] = 0;
    }
    *gantt_adet = 0;
    *baglam_degisimi = 0;
    *son_pid = -1;
}

/*
 * Yazan: Beyza Basaran
 * Gorev: Gantt semasina blok ekler ve kurallara gore baglam degisimini sayar.
 */
void gantt_ekle(int tip, int p_id, int bas, int son,
                int g_tip[], int g_pid[], int g_bas[], int g_son[],
                int *gantt_adet, int *baglam_degisimi, int *son_pid) {
    g_tip[*gantt_adet] = tip;
    g_pid[*gantt_adet] = p_id;
    g_bas[*gantt_adet] = bas;
    g_son[*gantt_adet] = son;
    (*gantt_adet)++;

    if (tip == 1) {
        if (*son_pid != -1 && *son_pid != p_id) {
            (*baglam_degisimi)++;
        }
        *son_pid = p_id;
    }
}

/*
 * Yazan: Beyza Basaran
 * Gorev: Donus ve bekleme surelerini hesaplar; ortalama bekleme ve donusu
 *        pointer parametrelerle dondurur.
 */
void ortalamalari_hesapla(int n, int gelis[], int cpu[], int bitis[],
                          int donus[], int bekleme[],
                          double *ort_bekleme, double *ort_donus) {
    int i;
    double top_bekleme = 0.0, top_donus = 0.0;
    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
        top_donus += donus[i];
        top_bekleme += bekleme[i];
    }
    *ort_bekleme = top_bekleme / n;
    *ort_donus = top_donus / n;
}

/*
 * Yazan: Beyza Basaran
 * Gorev: Gantt semasini (her satirda en fazla 6 blok), sonuc tablosunu
 *        ve ozet bilgilerini ekrana yazdirir.
 */
void sonuclari_yazdir(char baslik[], int n, int pid[], int gelis[], int cpu[],
                      int bitis[], int donus[], int bekleme[],
                      int g_tip[], int g_pid[], int g_bas[], int g_son[],
                      int gantt_adet, double ort_bekleme, double ort_donus,
                      int baglam_degisimi) {
    int i;
    printf("\n================ %s ================\n", baslik);
    printf("Gantt Semasi:\n");
    for (i = 0; i < gantt_adet; i++) {
        if (g_tip[i] == 1)
            printf("[P%d %d-%d] ", g_pid[i], g_bas[i], g_son[i]);
        else
            printf("[BOS %d-%d] ", g_bas[i], g_son[i]);

        if ((i + 1) % 6 == 0) printf("\n");
    }
    if (gantt_adet % 6 != 0) printf("\n");

    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
    printf("Ortalama Bekleme: %.2f | Ortalama Donus: %.2f | Baglam Degisimi: %d\n",
           ort_bekleme, ort_donus, baglam_degisimi);
}

/*
 * Yazan: Beyza Basaran
 * Gorev: FCFS (First Come First Served) zamanlama algoritmasini calistirir.
 */
void calistir_fcfs(int n, int pid[], int gelis[], int cpu[],
                   double *ort_bek, double *ort_don) {
    int bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC], bitti[MAX_SUREC];
    int g_tip[MAX_BLOK], g_pid[MAX_BLOK], g_bas[MAX_BLOK], g_son[MAX_BLOK];
    int gantt_adet, baglam_degisimi, son_pid;
    int i, tamamlanan = 0, zaman = 0;

    sistemi_sifirla(n, bitis, donus, bekleme, &gantt_adet, &baglam_degisimi, &son_pid);
    for (i = 0; i < n; i++) bitti[i] = 0;

    while (tamamlanan < n) {
        int secilen = -1;
        for (i = 0; i < n; i++) {
            if (!bitti[i] && gelis[i] <= zaman) {
                if (secilen == -1 || gelis[i] < gelis[secilen] ||
                   (gelis[i] == gelis[secilen] && pid[i] < pid[secilen])) {
                    secilen = i;
                }
            }
        }
        if (secilen == -1) {
            int en_erken = 999999;
            for (i = 0; i < n; i++)
                if (!bitti[i] && gelis[i] < en_erken) en_erken = gelis[i];
            gantt_ekle(0, 0, zaman, en_erken, g_tip, g_pid, g_bas, g_son,
                       &gantt_adet, &baglam_degisimi, &son_pid);
            zaman = en_erken;
        } else {
            gantt_ekle(1, pid[secilen], zaman, zaman + cpu[secilen],
                       g_tip, g_pid, g_bas, g_son,
                       &gantt_adet, &baglam_degisimi, &son_pid);
            zaman += cpu[secilen];
            bitis[secilen] = zaman;
            bitti[secilen] = 1;
            tamamlanan++;
        }
    }
    ortalamalari_hesapla(n, gelis, cpu, bitis, donus, bekleme, ort_bek, ort_don);
    sonuclari_yazdir("FCFS", n, pid, gelis, cpu, bitis, donus, bekleme,
                     g_tip, g_pid, g_bas, g_son, gantt_adet,
                     *ort_bek, *ort_don, baglam_degisimi);
}

/*
 * Yazan: Beyza Basaran
 * Gorev: Kesintisiz SJF (Shortest Job First) zamanlama algoritmasini calistirir.
 */
void calistir_sjf(int n, int pid[], int gelis[], int cpu[],
                  double *ort_bek, double *ort_don) {
    int bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC], bitti[MAX_SUREC];
    int g_tip[MAX_BLOK], g_pid[MAX_BLOK], g_bas[MAX_BLOK], g_son[MAX_BLOK];
    int gantt_adet, baglam_degisimi, son_pid;
    int i, tamamlanan = 0, zaman = 0;

    sistemi_sifirla(n, bitis, donus, bekleme, &gantt_adet, &baglam_degisimi, &son_pid);
    for (i = 0; i < n; i++) bitti[i] = 0;

    while (tamamlanan < n) {
        int secilen = -1;
        for (i = 0; i < n; i++) {
            if (!bitti[i] && gelis[i] <= zaman) {
                if (secilen == -1 || cpu[i] < cpu[secilen] ||
                   (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]) ||
                   (cpu[i] == cpu[secilen] && gelis[i] == gelis[secilen] && pid[i] < pid[secilen])) {
                    secilen = i;
                }
            }
        }
        if (secilen == -1) {
            int en_erken = 999999;
            for (i = 0; i < n; i++)
                if (!bitti[i] && gelis[i] < en_erken) en_erken = gelis[i];
            gantt_ekle(0, 0, zaman, en_erken, g_tip, g_pid, g_bas, g_son,
                       &gantt_adet, &baglam_degisimi, &son_pid);
            zaman = en_erken;
        } else {
            gantt_ekle(1, pid[secilen], zaman, zaman + cpu[secilen],
                       g_tip, g_pid, g_bas, g_son,
                       &gantt_adet, &baglam_degisimi, &son_pid);
            zaman += cpu[secilen];
            bitis[secilen] = zaman;
            bitti[secilen] = 1;
            tamamlanan++;
        }
    }
    ortalamalari_hesapla(n, gelis, cpu, bitis, donus, bekleme, ort_bek, ort_don);
    sonuclari_yazdir("SJF", n, pid, gelis, cpu, bitis, donus, bekleme,
                     g_tip, g_pid, g_bas, g_son, gantt_adet,
                     *ort_bek, *ort_don, baglam_degisimi);
}

/*
 * Yazan: Beyza Basaran
 * Gorev: Tur tabanli Round Robin zamanlama algoritmasini calistirir.
 */
void calistir_rr(int n, int pid[], int gelis[], int cpu[], int quantum,
                 double *ort_bek, double *ort_don) {
    int bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC], kalan[MAX_SUREC];
    int g_tip[MAX_BLOK], g_pid[MAX_BLOK], g_bas[MAX_BLOK], g_son[MAX_BLOK];
    int gantt_adet, baglam_degisimi, son_pid;
    int i, tamamlanan = 0, zaman = 0;

    sistemi_sifirla(n, bitis, donus, bekleme, &gantt_adet, &baglam_degisimi, &son_pid);
    for (i = 0; i < n; i++) kalan[i] = cpu[i];

    while (tamamlanan < n) {
        int bu_tur_calisti = 0;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0 && gelis[i] <= zaman) {
                int calisma = (kalan[i] < quantum) ? kalan[i] : quantum;
                gantt_ekle(1, pid[i], zaman, zaman + calisma,
                           g_tip, g_pid, g_bas, g_son,
                           &gantt_adet, &baglam_degisimi, &son_pid);
                zaman += calisma;
                kalan[i] -= calisma;
                bu_tur_calisti = 1;
                if (kalan[i] == 0) {
                    bitis[i] = zaman;
                    tamamlanan++;
                }
            }
        }
        if (!bu_tur_calisti && tamamlanan < n) {
            int en_erken = 999999;
            for (i = 0; i < n; i++)
                if (kalan[i] > 0 && gelis[i] < en_erken) en_erken = gelis[i];
            gantt_ekle(0, 0, zaman, en_erken, g_tip, g_pid, g_bas, g_son,
                       &gantt_adet, &baglam_degisimi, &son_pid);
            zaman = en_erken;
        }
    }
    ortalamalari_hesapla(n, gelis, cpu, bitis, donus, bekleme, ort_bek, ort_don);
    sonuclari_yazdir("ROUND ROBIN", n, pid, gelis, cpu, bitis, donus, bekleme,
                     g_tip, g_pid, g_bas, g_son, gantt_adet,
                     *ort_bek, *ort_don, baglam_degisimi);
}

/*
 * Yazan: Beyza Basaran
 * Gorev: Programi baslatir, FCFS, SJF ve Round Robin algoritmalarini
 *        calistirir ve ortalama bekleme surelerine gore karsilastirir.
 */
int main() {
    int n, quantum;
    int pid[MAX_SUREC], gelis[MAX_SUREC], cpu[MAX_SUREC];
    double fcfs_bek, fcfs_don, sjf_bek, sjf_don, rr_bek, rr_don;

    verileri_oku(&n, pid, gelis, cpu, &quantum);

    calistir_fcfs(n, pid, gelis, cpu, &fcfs_bek, &fcfs_don);
    calistir_sjf(n, pid, gelis, cpu, &sjf_bek, &sjf_don);
    calistir_rr(n, pid, gelis, cpu, quantum, &rr_bek, &rr_don);

    printf("\n================ KARSILASTIRMA ================\n");
    printf("Ortalama Bekleme -> FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n",
           fcfs_bek, sjf_bek, rr_bek);

    if (fcfs_bek <= sjf_bek && fcfs_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresi: FCFS (%.2f)\n", fcfs_bek);
    } else if (sjf_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresi: SJF (%.2f)\n", sjf_bek);
    } else {
        printf("En dusuk ortalama bekleme suresi: Round Robin (%.2f)\n", rr_bek);
    }

    return 0;
}
