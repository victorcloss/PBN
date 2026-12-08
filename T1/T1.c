#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int width;
    int height;
    int maxval;
    int*** pixels;
} PPMImage;

// Trabalho feito por
// Victor Closs
// Pedro Wagner 


PPMImage* createPPMImage(int width, int height) {
    PPMImage* img = (PPMImage*)malloc(sizeof(PPMImage));
    if (!img) {
        printf("Erro: Falha na alocação de memória para a imagem\n");
        return NULL;
    }
    
    img->width = width;
    img->height = height;
    
    img->pixels = (int***)malloc(height * sizeof(int**));
    if (!img->pixels) {
        printf("Erro: Falha na alocação de memória para as linhas de pixels\n");
        free(img);
        return NULL;
    }
    
    for (int i = 0; i < height; i++) {
        img->pixels[i] = (int**)malloc(width * sizeof(int*));
        if (!img->pixels[i]) {
            printf("Erro: Falha na alocação de memória para as colunas de pixels\n");
            for (int j = 0; j < i; j++) {
                free(img->pixels[j]);
            }
            free(img->pixels);
            free(img);
            return NULL;
        }
        
        for (int j = 0; j < width; j++) {
            img->pixels[i][j] = (int*)malloc(3 * sizeof(int));
            if (!img->pixels[i][j]) {
                printf("Erro: Falha na alocação de memória para os canais RGB\n");
                for (int k = 0; k < j; k++) {
                    free(img->pixels[i][k]);
                }
                for (int k = 0; k < i; k++) {
                    for (int l = 0; l < width; l++) {
                        free(img->pixels[k][l]);
                    }
                    free(img->pixels[k]);
                }
                free(img->pixels);
                free(img);
                return NULL;
            }
        }
    }
    
    return img;
}

void freePPMImage(PPMImage* img) {
    if (!img) return;
    
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            free(img->pixels[i][j]);
        }
        free(img->pixels[i]);
    }
    free(img->pixels);
    free(img);
}

PPMImage* loadPPMImage(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (!fp) {
        printf("Erro: Não foi possível abrir o arquivo %s\n", filename);
        return NULL;
    }
    
    char format[3] = "";
    int width, height, maxval;
    
    if (fscanf(fp, "%2s", format) != 1 || strcmp(format, "P3") != 0) {
        printf("Erro: Formato %s não suportado. Apenas P3 (PPM) é suportado.\n", format);
        fclose(fp);
        return NULL;
    }
    
    if (fscanf(fp, "%d %d", &width, &height) != 2 || fscanf(fp, "%d", &maxval) != 1
        || width <= 0 || height <= 0 || maxval <= 0) {
        printf("Erro: Cabeçalho PPM inválido em %s\n", filename);
        fclose(fp);
        return NULL;
    }
    
    PPMImage* img = createPPMImage(width, height);
    if (!img) {
        fclose(fp);
        return NULL;
    }
    
    img->maxval = maxval;
    
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (fscanf(fp, "%d %d %d", &img->pixels[i][j][0], &img->pixels[i][j][1], &img->pixels[i][j][2]) != 3) {
                printf("Erro: Arquivo %s terminou antes do esperado\n", filename);
                freePPMImage(img);
                fclose(fp);
                return NULL;
            }
        }
    }
    
    fclose(fp);
    return img;
}

int savePPMImage(PPMImage* img, const char* filename) {
    if (!img) {
        printf("Erro: Imagem inválida\n");
        return 0;
    }
    
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        printf("Erro: Não foi possível criar o arquivo %s\n", filename);
        return 0;
    }
    
    fprintf(fp, "P3\n");
    fprintf(fp, "%d %d\n", img->width, img->height);
    fprintf(fp, "%d\n", img->maxval);
    
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            fprintf(fp, "%d %d %d\n", 
                    img->pixels[i][j][0], 
                    img->pixels[i][j][1], 
                    img->pixels[i][j][2]);
        }
    }
    
    fclose(fp);
    return 1;
}

PPMImage* convertToGrayscale(PPMImage* img) {
    if (!img) return NULL;
    
    PPMImage* gray = createPPMImage(img->width, img->height);
    if (!gray) return NULL;
    
    gray->maxval = img->maxval;
    
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            int grayValue = (int)(0.299 * img->pixels[i][j][0] + 
                                 0.587 * img->pixels[i][j][1] + 
                                 0.114 * img->pixels[i][j][2]);
            
            gray->pixels[i][j][0] = grayValue;
            gray->pixels[i][j][1] = grayValue;
            gray->pixels[i][j][2] = grayValue;
        }
    }
    
    return gray;
}

PPMImage* convertToNegative(PPMImage* img) {
    if (!img) return NULL;
    
    PPMImage* negative = createPPMImage(img->width, img->height);
    if (!negative) return NULL;
    
    negative->maxval = img->maxval;
    
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            negative->pixels[i][j][0] = img->maxval - img->pixels[i][j][0];
            negative->pixels[i][j][1] = img->maxval - img->pixels[i][j][1];
            negative->pixels[i][j][2] = img->maxval - img->pixels[i][j][2];
        }
    }
    
    return negative;
}

PPMImage* convertToXRay(PPMImage* img) {
    if (!img) return NULL;
    
    PPMImage* gray = convertToGrayscale(img);
    if (!gray) return NULL;
    
    float factor = 1.5;
    
    for (int i = 0; i < gray->height; i++) {
        for (int j = 0; j < gray->width; j++) {
            int value = (int)(gray->pixels[i][j][0] * factor);
            
            if (value > gray->maxval) value = gray->maxval;
            
            gray->pixels[i][j][0] = value;
            gray->pixels[i][j][1] = value;
            gray->pixels[i][j][2] = value;
        }
    }
    
    return gray;
}

PPMImage* convertToSepia(PPMImage* img) {
    if (!img) return NULL;
    
    PPMImage* sepia = createPPMImage(img->width, img->height);
    if (!sepia) return NULL;
    
    sepia->maxval = img->maxval;
    
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            int r = img->pixels[i][j][0];
            int g = img->pixels[i][j][1];
            int b = img->pixels[i][j][2];
            
            int newR = (int)(r * 1.1);
            int newG = (int)(g * 1.1);
            int newB = (int)(b * 0.9);
            
            if (newR > img->maxval) newR = img->maxval;
            if (newG > img->maxval) newG = img->maxval;
            if (newB > img->maxval) newB = img->maxval;
            
            sepia->pixels[i][j][0] = newR;
            sepia->pixels[i][j][1] = newG;
            sepia->pixels[i][j][2] = newB;
        }
    }
    
    return sepia;
}

PPMImage* rotate90Degrees(PPMImage* img) {
    if (!img) return NULL;
    
    PPMImage* rotated = createPPMImage(img->height, img->width);
    if (!rotated) return NULL;
    
    rotated->maxval = img->maxval;
    
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            rotated->pixels[j][img->height - 1 - i][0] = img->pixels[i][j][0];
            rotated->pixels[j][img->height - 1 - i][1] = img->pixels[i][j][1];
            rotated->pixels[j][img->height - 1 - i][2] = img->pixels[i][j][2];
        }
    }
    
    return rotated;
}

PPMImage* rotate180Degrees(PPMImage* img) {
    if (!img) return NULL;
    
    PPMImage* rotated = createPPMImage(img->width, img->height);
    if (!rotated) return NULL;
    
    rotated->maxval = img->maxval;
    
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            rotated->pixels[img->height - 1 - i][img->width - 1 - j][0] = img->pixels[i][j][0];
            rotated->pixels[img->height - 1 - i][img->width - 1 - j][1] = img->pixels[i][j][1];
            rotated->pixels[img->height - 1 - i][img->width - 1 - j][2] = img->pixels[i][j][2];
        }
    }
    
    return rotated;
}

int main() {
    char inputFilename[100];
    char outputFilename[100];
    int option;
    
    printf("Digite o nome do arquivo de imagem PPM (formato *.ppm): ");
    if (scanf("%99s", inputFilename) != 1) {
        return 1;
    }
    
    PPMImage* inputImage = loadPPMImage(inputFilename);
    if (!inputImage) {
        printf("Erro ao carregar a imagem. Verifique se o arquivo existe e está no formato P3 (PPM).\n");
        return 1;
    }
    
    printf("\nImagem '%s' carregada com sucesso!\n", inputFilename);
    printf("Dimensões: %d x %d\n", inputImage->width, inputImage->height);
    
    printf("\nEscolha uma opção de transformação:\n");
    printf("1. Colorida -> Gerar uma imagem tons de cinza\n");
    printf("2. Colorida -> Gerar uma imagem negativa\n");
    printf("3. Colorida -> Gerar uma imagem raio-x\n");
    printf("4. Colorida -> Gerar uma imagem envelhecida (sépia)\n");
    printf("5. Colorida -> Rotacionar a imagem 90°\n");
    printf("6. Colorida -> Rotacionar a imagem 180°\n");
    printf("Opção: ");
    if (scanf("%d", &option) != 1) {
        printf("Opção inválida!\n");
        freePPMImage(inputImage);
        return 1;
    }
    
    PPMImage* outputImage = NULL;
    
    switch (option) {
        case 1:
            outputImage = convertToGrayscale(inputImage);
            strcpy(outputFilename, "grayscale_");
            break;
        case 2:
            outputImage = convertToNegative(inputImage);
            strcpy(outputFilename, "negative_");
            break;
        case 3:
            outputImage = convertToXRay(inputImage);
            strcpy(outputFilename, "xray_");
            break;
        case 4:
            outputImage = convertToSepia(inputImage);
            strcpy(outputFilename, "sepia_");
            break;
        case 5:
            outputImage = rotate90Degrees(inputImage);
            strcpy(outputFilename, "rotated90_");
            break;
        case 6:
            outputImage = rotate180Degrees(inputImage);
            strcpy(outputFilename, "rotated180_");
            break;
        default:
            printf("Opção inválida!\n");
            freePPMImage(inputImage);
            return 1;
    }
    
    if (!outputImage) {
        printf("Erro ao processar a imagem!\n");
        freePPMImage(inputImage);
        return 1;
    }
    
    strcat(outputFilename, inputFilename);
    
    if (savePPMImage(outputImage, outputFilename)) {
        printf("Imagem processada salva como '%s'\n", outputFilename);
    } else {
        printf("Erro ao salvar a imagem processada!\n");
    }
    
    freePPMImage(inputImage);
    freePPMImage(outputImage);
    
    return 0;
}