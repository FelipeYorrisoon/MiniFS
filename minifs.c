#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define MINIFS_MAGIC 0x4D465331

typedef struct
{
    uint32_t magic;
    uint32_t version;
} minifs_superblock_t;

int main(void)

{
    minifs_superblock_t sb;

    sb.magic = MINIFS_MAGIC; // identificador utilizado para reconhecer o formato do filesystem.
    sb.version = 1;          // identifica a versão do formato do MiniFS.

    FILE *disk = fopen("minifs.img", "wb");

    if (disk == NULL)
    {
        perror("Error ao abrir o disco");
        return 1;
    }

    printf("Magic: 0x%08X\n", sb.magic);
    printf("Version: %u\n", sb.version);
    printf("Tamanho do Superblock: %zu bytes\n", sizeof(minifs_superblock_t));

    size_t written = fwrite(&sb, sizeof(sb), 1, disk);
    if (written != 1)

    {
        perror("Erro ao escrever o Superblock");
        fclose(disk);
        return 1;
    }

    fclose(disk);
    return 0;
}