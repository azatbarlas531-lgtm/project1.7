
#include <stdlib.h>
#include <stdint.h>

// --- 1. ENUM VE UNION YAPISI (Bellek Tasarrufu Ýçin) ---
typedef enum {
    TYPE_FLOAT32,
    TYPE_INT8
} DataType;

typedef union {
    float* f32_ptr;    // 32-bit veriler için (Hassas ama aðýr)
    int8_t* i8_ptr;    // 8-bit veriler için (Hafif ve hýzlý)
} TensorData;

typedef struct {
    TensorData data;
    DataType type;
    int rows;
    int cols;
    int size;
} Tensor;

// --- 2. TENSOR OLUÞTURMA VE BELLEK YÖNETÝMÝ ---
Tensor create_tensor(int rows, int cols, DataType type) {
    Tensor t;
    t.rows = rows;
    t.cols = cols;
    t.size = rows * cols;
    t.type = type;

    if (type == TYPE_FLOAT32) {
        t.data.f32_ptr = (float*)malloc(t.size * sizeof(float));
    } else {
        t.data.i8_ptr = (int8_t*)malloc(t.size * sizeof(int8_t));
    }
    return t;
}

// --- 3. QUANTIZATION DEMOSU (Hassas Veriyi Sýkýþtýrma) ---
// Float veriyi -128 ile 127 arasýndaki tam sayýlara dönüþtürür.
void quantize_float_to_int8(Tensor* float_tensor, Tensor* int8_tensor) {
    if (float_tensor->type != TYPE_FLOAT32 || int8_tensor->type != TYPE_INT8) return;

    printf("\n--- Quantization Baslatildi (Float32 -> Int8) ---\n");
    for (int i = 0; i < float_tensor->size; i++) {
        // Basit bir ölçekleme: Float deðeri 100 ile çarpýp int8'e döküyoruz
        float val = float_tensor->data.f32_ptr[i];
        int8_tensor->data.i8_ptr[i] = (int8_t)(val * 100.0f);
    }
    printf("Donusum tamamlandi. Bellek kullanimi %%75 azaldi!\n");
}

// --- 4. MATRÝS YÖNETÝMÝ VE YAZDIRMA ---
void print_tensor(Tensor* t) {
    for (int i = 0; i < t->rows; i++) {
        for (int j = 0; j < t->cols; j++) {
            if (t->type == TYPE_FLOAT32)
                printf("%.2f\t", t->data.f32_ptr[i * t->cols + j]);
            else
                printf("%d\t", t->data.i8_ptr[i * t->cols + j]);
        }
        printf("\n");
    }
}

int main() {
    printf("Gomulu Sistem Tensor Yonetim Uygulamasi Basliyor...\n");

    // 1. Adým: Float Matris Oluþtur (Örneðin 2x2)
    Tensor my_float_tensor = create_tensor(2, 2, TYPE_FLOAT32);
    my_float_tensor.data.f32_ptr[0] = 0.55f;
    my_float_tensor.data.f32_ptr[1] = 1.22f;
    my_float_tensor.data.f32_ptr[2] = -0.45f;
    my_float_tensor.data.f32_ptr[3] = 0.89f;

    printf("\nOrijinal Float Matris (32-bit):\n");
    print_tensor(&my_float_tensor);

    // 2. Adým: Int8 Matris Oluþtur (Quantization Hedefi)
    Tensor my_int8_tensor = create_tensor(2, 2, TYPE_INT8);

    // 3. Adým: Quantization (Tip Dönüþümü Uygula)
    quantize_float_to_int8(&my_float_tensor, &my_int8_tensor);

    printf("\nSikistirilmis Int8 Matris (8-bit):\n");
    print_tensor(&my_int8_tensor);

    // Belleði serbest býrak
    free(my_float_tensor.data.f32_ptr);
    free(my_int8_tensor.data.i8_ptr);

    return 0;
}
