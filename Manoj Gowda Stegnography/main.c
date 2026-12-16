#include <stdio.h>
#include "encode.h"
#include "decode.h"

static void print_usage(const char *prog_name)
{
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "  %s -e <source.bmp> <secret_file> [output.bmp]\n",
            prog_name);
    fprintf(stderr, "  %s -d <stego.bmp> [output_file]\n",
            prog_name);
}

int main(int argc, char *argv[])
{
    EncodeInfo encodeInfo = {0};
    DecodeInfo decodeInfo = {0};
    Opr_type opr;

    if (argc < 2)
    {
        print_usage(argv[0]);
        return 1;
    }

    opr = check_operation(argv[1]);

    if (opr == encode)
    {
        if (argc < 4 || argc > 5)
        {
            print_usage(argv[0]);
            return 1;
        }

        if (do_encoding(argv, &encodeInfo) != success)
        {
            fprintf(stderr, "ERROR: Encoding failed.\n");
            return 1;
        }

        return 0;
    }

    if (opr == decode)
    {
        if (argc < 3 || argc > 4)
        {
            print_usage(argv[0]);
            return 1;
        }

        if (do_decoding(argv, &decodeInfo) != success)
        {
            fprintf(stderr, "ERROR: Decoding failed.\n");
            return 1;
        }

        return 0;
    }

    print_usage(argv[0]);
    return 1;
}