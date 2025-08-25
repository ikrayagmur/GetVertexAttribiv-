// TC-11 (Bilgi): params isaretcisi gecersiz (NULL) olursa davranis tanimsizdir.
// Test ETMEYIN: Uygulama co̧kebilir. Bu dosya sadece bilgilendiricidir.
#include <stdio.h>
int main(void){
    printf("TC-11: params isaretcisi GECERLI olmalidir. NULL vermek tanimsiz davranistir.\n");
    printf("Bu durum OpenGL ES 2.0 tarafindan hata kodu ile garanti edilmez; test edilmez.\n");
    return 0;
}
