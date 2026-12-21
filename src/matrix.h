#ifndef MATRIX_H
#define MATRIX_H

#include <primitives.h>

typedef struct {
    FX32 data[4][4];
} MAT4FX;

MAT4FX MulMatrix(const MAT4FX* A, const MAT4FX* B) {
    MAT4FX result;
    for (UINT32 i = 0; i < 4; ++i) {
        for (UINT32 j = 0; j < 4; ++j) {
            FX32 sum = 0;
            for (UINT32 k = 0; k < 4; ++k) {
                sum += FxMul(A->data[i][k], B->data[k][j]);
            }
            result.data[i][j] = sum;
        }
    }
    return result;
}

#endif //MATRIX_H