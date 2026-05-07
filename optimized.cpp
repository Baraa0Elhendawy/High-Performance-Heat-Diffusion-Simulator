#include "globals.h"

void optimized(const int time){

    for(int t = 1; t<= time; ++t){
        #pragma omp parallel for
        for(int ii = 1; ii<R-1; ii += TILE){
            int ii_end = min(ii + TILE , R-1);
            for(int jj = 1; jj<C-1; jj += TILE){
                int jj_end = min(jj + TILE , C-1);
                for(int i = ii; i<ii_end; ++i){
                    int j = jj;
                    for(; j+31<jj_end; j += 32){
                       
                        __m256 top, bottom, left, right, sum, result;
                        // Block 1:
                         top    = _mm256_loadu_ps(&old[i-1][j]);
                         bottom = _mm256_loadu_ps(&old[i+1][j]);
                         left   = _mm256_loadu_ps(&old[i][j-1]);
                         right  = _mm256_loadu_ps(&old[i][j+1]);

                         sum = _mm256_add_ps(top, bottom);
                         sum        = _mm256_add_ps(sum, left);
                         sum        = _mm256_add_ps(sum, right);

                         result = _mm256_mul_ps(sum, _mm256_set1_ps(0.25f));
                         _mm256_storeu_ps(&nw[i][j], result);

                        // Block 2:
                         top    = _mm256_loadu_ps(&old[i-1][j+8]);
                         bottom = _mm256_loadu_ps(&old[i+1][j+8]);
                         left   = _mm256_loadu_ps(&old[i][j+8-1]);
                         right  = _mm256_loadu_ps(&old[i][j+8+1]);

                         sum = _mm256_add_ps(top, bottom);
                         sum        = _mm256_add_ps(sum, left);
                         sum        = _mm256_add_ps(sum, right);

                         result = _mm256_mul_ps(sum, _mm256_set1_ps(0.25f));
                         _mm256_storeu_ps(&nw[i][j+8], result);
                        
                        // Block 3:
                         top    = _mm256_loadu_ps(&old[i-1][j+16]);
                         bottom = _mm256_loadu_ps(&old[i+1][j+16]);
                         left   = _mm256_loadu_ps(&old[i][j+16-1]);
                         right  = _mm256_loadu_ps(&old[i][j+16+1]);

                         sum = _mm256_add_ps(top, bottom);
                         sum        = _mm256_add_ps(sum, left);
                         sum        = _mm256_add_ps(sum, right);

                         result = _mm256_mul_ps(sum, _mm256_set1_ps(0.25f));
                        _mm256_storeu_ps(&nw[i][j+16], result);
                        
                        // Block 4:
                         top    = _mm256_loadu_ps(&old[i-1][j+24]);
                         bottom = _mm256_loadu_ps(&old[i+1][j+24]);
                         left   = _mm256_loadu_ps(&old[i][j+24-1]);
                         right  = _mm256_loadu_ps(&old[i][j+24+1]);

                         sum = _mm256_add_ps(top, bottom);
                         sum        = _mm256_add_ps(sum, left);
                         sum        = _mm256_add_ps(sum, right);

                         result = _mm256_mul_ps(sum, _mm256_set1_ps(0.25f));
                         _mm256_storeu_ps(&nw[i][j+24], result);                        
                    }
                    for(; j<jj_end; ++j){
                        // DO REMAINDER STUFF
                        nw[i][j] = (old[i][j-1] + old[i][j+1] + old[i-1][j] + old[i+1][j]) / 4.0F;
                    }
                }
            }
        }

       swap(old  ,  nw);
    
    }
}