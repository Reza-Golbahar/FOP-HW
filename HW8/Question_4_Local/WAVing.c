#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#define MALE_MIN 85
#define MALE_MAX 190
#define FEMALE_MIN 165
#define FEMALE_MAX 300
//403105725
#define PI 3.14159265358979323846

#pragma pack(push, 1)
typedef struct {
    char chunkID[4];
    uint32_t chunkSize;
    char format[4];
    char subchunk1ID[4];
    uint32_t subchunk1Size;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char subchunk2ID[4];
    uint32_t subchunk2Size;
} WaveHeader;
#pragma pack(pop)

typedef struct {
    double frequency;
    double magnitude;
} FourierElement;

void fft(double *real, double *imag, unsigned int n) {
    if (n <= 1)
        return;

    unsigned int half = n / 2;
    double *evenReal = malloc(half * sizeof(double));
    double *evenImag = malloc(half * sizeof(double));
    double *oddReal = malloc(half * sizeof(double));
    double *oddImag = malloc(half * sizeof(double));
    if (!evenReal  || !evenImag 
        || !oddReal
         || !oddImag) {
        fprintf(stderr, "Memory allocation error in fft\n");
        exit(1);
    }

    for (unsigned int i = 0; i < half; i++) {
        evenReal[i] = real[i * 2];
        evenImag[i] = imag[i * 2];
        oddReal[i] = real[i * 2 + 1];
        oddImag[i] = imag[i * 2 + 1];
    }

    fft(evenReal, evenImag, half);
    fft(oddReal, oddImag, half);

    for (unsigned int k = 0; k < half; k++) {
        double angle = -2 * PI * k / n;
        double cosAngle = cos(angle);
        double sinAngle = sin(angle);
        double tReal = cosAngle * oddReal[k] - sinAngle * oddImag[k];
        double tImag = sinAngle * oddReal[k] + cosAngle * oddImag[k];
        real[k] = evenReal[k] + tReal;
        imag[k] = evenImag[k] + tImag;
        real[k + half] = evenReal[k] - tReal;
        imag[k + half] = evenImag[k] - tImag;
    }

    free(evenReal);
    free(evenImag);
    free(oddReal);
    free(oddImag);
}

unsigned int apply_fourier(FourierElement *dest, void *wave_data, unsigned int size,
                           unsigned int num_channels, unsigned int bit_depth, unsigned int sample_rate) {
    unsigned int bytes_per_channel = bit_depth / 8;
    unsigned int block_align = num_channels * bytes_per_channel;
    unsigned int num_samples = size / block_align;

    double *real = malloc(num_samples * sizeof(double));
    double *imag = malloc(num_samples * sizeof(double));
    if (!real || !imag) {
        fprintf(stderr, "Memory allocation error in apply_fourier\n");
        exit(1);
    }

    uint8_t *data = (uint8_t *) wave_data;
    for (unsigned int i = 0; i < num_samples; i++) {
        uint32_t sample = 0;
        memcpy(&sample, data + i * block_align, bytes_per_channel);
        sample &= ((1UL << bit_depth) - 1);
        real[i] = (double) sample;
        imag[i] = 0.0;
    }

    fft(real, imag, num_samples);

    for (unsigned int i = 0; i < num_samples; i++) {
        dest[i].magnitude = sqrt(real[i] * real[i] + imag[i] * imag[i]) / num_samples; // نرمال‌سازی
        dest[i].frequency = ((double) i * sample_rate) / num_samples;
    }

    free(real);
    free(imag);
    return num_samples;
}

void print_info(WaveHeader *header) {
    if (header->audioFormat == 1) { // PCM
        printf("Audio Format: PCM\n");
    } else {
        if (header->audioFormat == 3)
            printf("Audio Format: IEEE 754 Float\n");
        else if (header->audioFormat == 6)
            printf("Audio Format: A-Law\n");
        else if (header->audioFormat == 7)
            printf("Audio Format: Mu-Law\n");
        else
            printf("Audio Format: Unknown\n");
        return;
    }

    if (header->numChannels == 1)
        printf("Channels: Mono\n");
    else if (header->numChannels == 2)
        printf("Channels: Stereo\n");
    else
        printf("Channels: %d\n", header->numChannels);
        printf("%dHz - %d bit\n", header->sampleRate, header->bitsPerSample);
    int length = header->subchunk2Size / header->byteRate;
    printf("Length: %d seconds\n", length);
}

uint8_t *read_wave_file(const char *filename, WaveHeader *header) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "Cannot open file %s\n", filename);
        exit(1);
    }
    if (fread(header, sizeof(WaveHeader), 1, fp) != 1) {
        fprintf(stderr, "Error reading WAV header\n");
        fclose(fp);
        exit(1);
    }
    if (strncmp(header->chunkID, "RIFF", 4) || strncmp(header->format, "WAVE", 4)) {
        fprintf(stderr, "Invalid WAV file format\n");
        fclose(fp);
        exit(1);
    }
    uint8_t *data = malloc(header->subchunk2Size);
    if (!data) {
        fprintf(stderr, "Memory allocation error for wave data\n");
        fclose(fp);
        exit(1);
    }
    if (fread(data, 1, header->subchunk2Size, fp) != header->subchunk2Size) {
        fprintf(stderr, "Error reading wave data\n");
        free(data);
        fclose(fp);
        exit(1);
    }
    fclose(fp);
    return data;
}

void write_wave_file(const char *filename, WaveHeader *header, uint8_t *data) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Cannot open output file %s\n", filename);
        exit(1);
    }
    fwrite(header, sizeof(WaveHeader), 1, fp);
    fwrite(data, 1, header->subchunk2Size, fp);
    fclose(fp);
}


void command_reverse(WaveHeader *header, uint8_t *data, const char *output) {
    unsigned int blockSize = header->blockAlign;
    unsigned int numBlocks = header->subchunk2Size / blockSize;
    uint8_t *newData = malloc(header->subchunk2Size);
    if (!newData) {
        fprintf(stderr, "Memory allocation error in reverse\n");
        exit(1);
    }
    for (unsigned int i = 0; i < numBlocks; i++) {
        memcpy(newData + i * blockSize, data + (numBlocks - 1 - i) * blockSize, blockSize);
    }
    write_wave_file(output, header, newData);
    free(newData);
}

void command_gender(WaveHeader *header, uint8_t *data) {
    unsigned int bytes_per_channel = header->bitsPerSample / 8;
    unsigned int block_align = header->numChannels * bytes_per_channel;
    unsigned int num_samples = header->subchunk2Size / block_align;

    FourierElement *fourier = malloc(num_samples * sizeof(FourierElement));
    if (!fourier) {
        fprintf(stderr, "Memory allocation error in gender\n");
        exit(1);
    }
    unsigned int n = apply_fourier(fourier, data, header->subchunk2Size,
                                   header->numChannels, header->bitsPerSample, header->sampleRate);
    double male_sum = 0.0, male_count = 0;
    double female_sum = 0.0, female_count = 0;
    for (unsigned int i = 0; i < n; i++) {
        double f = fourier[i].frequency;
        double m = fourier[i].magnitude;
        if (f >= MALE_MIN && f <= MALE_MAX) {
            male_sum += m;
            male_count++;
        }
        if (f >= FEMALE_MIN && f <= FEMALE_MAX) {
            female_sum += m;
            female_count++;
        }
    }
    double male_value = (male_count > 0) ? (male_sum / male_count) : 0;
    double female_value = (female_count > 0) ? (female_sum / female_count) : 0;

    char gender[10];
    double ratio = 0.0;
    if (male_value > female_value) {
        strcpy(gender, "Male");
        ratio = (female_value > 0) ? (male_value / female_value) : 0;
    } else {
        strcpy(gender, "Female");
        ratio = (male_value > 0) ? (female_value / male_value) : 0;
    }
    printf("%s (Value: %.2f)\n", gender, ratio);
    free(fourier);
}

void command_double_speed(WaveHeader *header, uint8_t *data, const char *output) {
    unsigned int blockSize = header->blockAlign;
    unsigned int numBlocks = header->subchunk2Size / blockSize;
    if (numBlocks % 2 == 1) {
        numBlocks--;
    }
    unsigned int newNumBlocks = (numBlocks + 1) / 2;
    uint32_t newDataSize = newNumBlocks * blockSize;
    uint8_t *newData = malloc(newDataSize);
    if (!newData) {
        fprintf(stderr, "Memory allocation error in double-speed\n");
        exit(1);
    }
    for (unsigned int i = 0, j = 0; i < numBlocks; i += 2, j++) {
        memcpy(newData + j * blockSize, data + i * blockSize, blockSize);
    }
    header->subchunk2Size = newDataSize;
    header->chunkSize = 36 + header->subchunk2Size;
    write_wave_file(output, header, newData);
    free(newData);
}

void command_double_speed_safe(WaveHeader *header, uint8_t *data, const char *output) {
    header->sampleRate *= 2;
    header->byteRate = header->sampleRate * header->blockAlign;
    write_wave_file(output, header, data);
}

int main(int argc, const char *argv[]) {
    if (argc == 1 || argc == 2 || argc > 4) {
        printf("Usages: %s <input_wave_file> <command> [output_file]\n", argv[0]);
        printf("Commands:\n");
        printf("\t--info\t\t\tDisplay information about the wave file\n");
        printf("\t--reverse\t\tReverse the wave file\n");
        printf("\t--gender\t\tDetermine the gender of the speaker in the wave file\n");
        printf("\t--double-speed\t\tDouble the speed of the wave file\n");
        printf("\t--double-speed-safe\tDouble the speed (lossless)\n");
        return 1;
    }

    const char *inputFile = argv[1];
    const char *command = argv[2];
    const char *outputFile = (argc == 4) ? argv[3] : NULL;

    WaveHeader header;
    uint8_t *waveData = read_wave_file(inputFile, &header);

    if (strcmp(command, "--info") == 0) {
        print_info(&header);
    } else if (strcmp(command, "--reverse") == 0) {
        if (!outputFile) {
            fprintf(stderr, "Output file is required for reverse command\n");
            free(waveData);
            return 1;
        }
        command_reverse(&header, waveData, outputFile);
    } else if (strcmp(command, "--gender") == 0) {
        command_gender(&header, waveData);
    } else if (strcmp(command, "--double-speed") == 0) {
        if (!outputFile) {
            fprintf(stderr, "Output file is required for double-speed command\n");
            free(waveData);
            return 1;
        }
        command_double_speed(&header, waveData, outputFile);
    } else if (strcmp(command, "--double-speed-safe") == 0) {
        if (!outputFile) {
            fprintf(stderr, "Output file is required for double-speed-safe command\n");
            free(waveData);
            return 1;
        }
        command_double_speed_safe(&header, waveData, outputFile);
    } else {
        printf("Invalid command\n");
        free(waveData);
        return 1;
    }

    free(waveData);
    return 0;
}