#include <stdio.h>
#include "library/models.h"
#include "library/billing.h"
#include "library/algorithm.h"
#include "library/ui.h"

int main(void) {
    SesiPC daftarPC[MAX_PC];
    initDataPC(daftarPC, MAX_PC);

    int program_aktif = 1;
    ViewMode active_view = VIEW_PC_TERISI;
    int indeks_cari = -1;
    int simulasi_menit = 0;

    while (program_aktif) {
        if (simulasi_menit > 0) {
            updateSiklusWaktu(daftarPC, MAX_PC, simulasi_menit);
            simulasi_menit = 0;
        }

        int terisi, kosong, hampir_habis, pendapatan;
        hitungStatistik(daftarPC, MAX_PC, &terisi, &kosong, &hampir_habis, &pendapatan);
        renderPanelStatik(terisi, kosong, hampir_habis, pendapatan);

        renderViewportDinamis(daftarPC, MAX_PC, active_view, indeks_cari);

        renderPanelBawah();
        int menu = bacaInputAngka(0, 7);

        switch (menu) {
            case 1: //Check-in PC
            {
                printf(" Nomor PC yang akan diisi (1-%d): ", MAX_PC);
                int no = bacaInputAngka(1, MAX_PC);
                if (daftarPC[no - 1].status != KOSONG) {
                    printf(" [!] PC %02d sedang terisi! Tekan Enter...", no);
                    getchar();
                } else {
                    char nama[50];
                    printf(" Nama Penyewa: ");
                    scanf(" %49[^\n]", nama);
                    while (getchar() != '\n');

                    printf(" Durasi Paket (1-12 jam): ");
                    int jam = bacaInputAngka(1, 12);
                    checkInPC(daftarPC, no, nama, jam);
                }
                break;
            }

            case 2: //Check-out PC
            {
                printf(" Nomor PC untuk Check-out (1-%d): ", MAX_PC);
                int no = bacaInputAngka(1, MAX_PC);
                if (daftarPC[no - 1].status != KOSONG) {
                    printf(" [!] PC %02d memang sudah kosong! Tekan Enter...", no);
                    getchar();
                } else {
                    checkOutPC(daftarPC, no);
                }
                break;
            }

            case 3: //Tambah Waktu
            {
                printf(" Nomor PC yang ingin ditambah waktu (1-%d): ", MAX_PC);
                int no = bacaInputAngka(1, MAX_PC);
                if (daftarPC[no - 1].status == KOSONG) {
                    printf(" [!] PC %02d kosong, tidak bisa tambah waktu! Tekan Enter...", no);
                    getchar();
                } else {
                    printf(" Tambahan Waktu (1-12 jam):");
                    int jam = bacaInputAngka(1, 12);
                    tambahWaktuPC(daftarPC, no, jam);
                }
                break;
            }

            case 4: //Tampilka unit PC terisi
                active_view = VIEW_PC_TERISI;
                break;

            case 5: //Tampilkan seluruh unit PC
                active_view = VIEW_SEMUA_PC;
                break;

            case 6: //Cari unit PC
            {
                printf(" Cari Berdasarkan: [1] Nomor PC [2] Nama Penyewa\n");
                int metode = bacaInputAngka(1, 2);
                if (metode == 1) {
                    printf(" Masukkan Nomor PC (1-%d): ", MAX_PC);
                    int target = bacaInputAngka(1, MAX_PC);
                    sortByNomorPC(daftarPC, MAX_PC);
                    indeks_cari = binarySearchByNomorPC(daftarPC, MAX_PC, target);
                } else {
                    char keyword[50];
                    printf(" Masukkan Nama Penyewa: ");
                    scanf(" %49[^\n]", keyword);
                    while (getchar() != '\n');
                    indeks_cari = linearSearchByPenyewa(daftarPC, MAX_PC, keyword);
                }
                active_view = VIEW_HASIL_CARI;
                break;
            }

            case 7://Simulasi waktu +10
                simulasi_menit = 10;
                break;

            case 0:
                program_aktif = 0;
                break;
        }
    }

    printf("\n Program selesai. Terima kasih!\n");
    return 0;
}