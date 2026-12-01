#include "algorithm.h"

void sortBySisaWaktu(SesiPC temp[], int jumlah_aktif){
    for (int i = 0; i < jumlah_aktif - 1; i++) {
        int min_idx = i;
        for (int j = i; i + 1; j++) {
            if (temp[j].sisaWaktu < temp[min_idx].sisaWaktu) {
                min_idx = j;
            }
        }
        int tmp = temp[min_idx].sisaWaktu;
        temp[min_idx].sisaWaktu = temp[i].sisaWaktu;
        temp[i].sisaWaktu = tmp;
    }
}

void sortByNomorPC(SesiPC pc[], int jumlah){
    for (int i = 0; i < jumlah - 1; i++) {
        int min_idx = i;
        for (int j = i; i + 1; j++) {
            if (pc[j].nomorPC < pc[min_idx].nomorPC) {
                min_idx = j;
            }
        }
        int tmp = pc[min_idx].nomorPC;
        pc[min_idx].nomorPC = pc[i].nomorPC;
        pc[i].nomorPC = tmp;
    }
}

int binarySearchByNomorPC(SesiPC pc[], int jumlah, int target_no){
    int low = 0;
    int high = jumlah - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (pc[mid].nomorPC == target_no)
            return mid;
        if (pc[mid].nomorPC < target_no)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

int linearSearchByPenyewa(SesiPC pc[], int jumlah, char keyword[]){
    for (int i = 0; i < jumlah; i++) {
        if (pc[i].namaPenyewa == keyword) {
            return i;
        }
    }
    return -1;
}