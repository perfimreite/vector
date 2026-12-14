#include <stdio.h>
#include <assert.h>

char type[64];
char id[64];

static void include_math()
{
    printf("%s\n", "#include <math.h>");
}

static void generate_types()
{
    printf("\n");
    printf("%s\n",    "typedef char           i8;");
    printf("%s\n",    "typedef short          i16;");
    printf("%s\n",    "typedef int            i32;");
    printf("%s\n",    "typedef long           i64;");

    printf("%s\n",    "typedef unsigned char  u8;");
    printf("%s\n",    "typedef unsigned short u16;");
    printf("%s\n",    "typedef unsigned int   u32;");
    printf("%s\n",    "typedef unsigned long  u64;");

    printf("%s\n",    "typedef float          f32;");
    printf("%s\n",    "typedef double         f64;");

    printf("%s\n",    "typedef u32            b32;");
    printf("\n");
}

static void implementation_guard_start()
{
    printf("#if defined(VECTOR_IMPLEMENTATION)\n");
    printf("\n");
}

static void implementation_guard_end()
{
    printf("#endif\n");
    printf("\n");
}

// Parameter names
static char ps[] = {'a', 'b'};
// Field names
static char fs[] = {'x', 'y', 'z', 'w'};

static void vector_decl(const char *T, int dims)
{
    sprintf(type, "V%i%s", dims, T);
    sprintf(id, "v%i%s", dims, T);

    assert(1 < dims && dims <= 4);

    printf("/*\n");
    printf("==============================\n");
    printf("%s DECLARATION\n", type);
    printf("==============================\n");
    printf("*/\n");
    printf("\n");

    // V?
    printf("typedef union %s %s;\n", type, type);
    printf("union %s {\n", type);
    printf("\tstruct {\n");
    for (int i = 0; i < dims; i++)
        printf("\t\t%s %c;\n", T, fs[i]);
    printf("\t};\n");
    printf("\n");
    printf("\t%s v[%i];\n", T, dims);
    printf("};\n");
    printf("\n");

    // v?_eq
    printf("b32 %s_eq(%s %c, %s %c);\n", id, type, ps[0], type, ps[1]);

    // v?_zero
    printf("b32 %s_zero(%s %c);\n", id, type, ps[0]);

    // v?_new
    printf("%s %s_new(", type, id);
    for (int i = 0; i < dims - 1; i++)
        printf("%s %c, ", T, fs[i]);
    printf("%s %c", T, fs[dims-1]);
    printf(");\n");

    // v?_fill
    printf("%s %s_fill(%s k);\n", type, id, T);

    // v?_add
    printf("%s %s_add(%s %c, %s %c);\n", type, id, type, ps[0], type, ps[1]);

    // v?_sub
    printf("%s %s_sub(%s %c, %s %c);\n", type, id, type, ps[0], type, ps[1]);

    // v?_mul
    printf("%s %s_mul(%s %c, %s %c);\n", type, id, type, ps[0], type, ps[1]);

    // v?_div
    printf("%s %s_div(%s %c, %s %c);\n", type, id, type, ps[0], type, ps[1]);

    // v?_normal
    printf("%s %s_normal(%s %c);\n", type, id, type, ps[0]);

    // v?_scale
    printf("%s %s_scale(%s %c, %s k);\n", type, id, type, ps[0], T);

    // TODO: rotate for 3/4 dimensional vectors?
    // v?_rotate
    if (dims == 2) {
        printf("%s %s_rotate(%s %c, %s angle);\n", type, id, type, ps[0], T);
    }

    // v?_floor
    printf("%s %s_floor(%s %c);\n", type, id, type, ps[0]);

    // v?_lerp
    printf("%s %s_lerp(%s %c, %s %c, %s t);\n", type, id, type, ps[0], type, ps[1], type);

    // v?_unit
    printf("%s %s_unit(%s %c);\n", type, id, type, ps[0]);

    // v?_square_len
    printf("f32 %s_square_len(%s %c);\n", id, type, ps[0]);

    // v?_len
    printf("f32 %s_len(%s %c);\n", id, type, ps[0]);

    // v?_dot_product
    printf("f32 %s_dot_product(%s %c, %s %c);\n", id, type, ps[0], type, ps[1]);

    printf("\n");
}

static void vector_impl(const char *T, int dims)
{
    sprintf(type, "V%i%s", dims, T);
    sprintf(id, "v%i%s", dims, T);

    assert(1 < dims && dims <= 4);

    printf("/*\n");
    printf("==============================\n");
    printf("%s IMPLEMENTATION\n", type);
    printf("==============================\n");
    printf("*/\n");
    printf("\n");

    // v?_eq
    printf("b32 %s_eq(%s %c, %s %c)\n", id, type, ps[0], type, ps[1]);
    printf("{\n");
    printf("\treturn ");
    for (int i = 0; i < dims - 1; i++)
        printf("%c.%c == %c.%c && ", ps[0], fs[i], ps[1], fs[1]);
    printf("%c.%c == %c.%c;\n", ps[0], fs[dims-1], ps[1], fs[dims-1]);
    printf("}\n");
    printf("\n");

    // v?_zero
    printf("b32 %s_zero(%s %c)\n", id, type, ps[0]);
    printf("{\n");
    printf("\treturn %s_eq(%c, %s_new(", id, ps[0], id);
    for (int i = 0; i < dims - 1; i++)
        printf("0, ");
    printf("0));\n");
    printf("}\n");
    printf("\n");

    // v?_new
    printf("%s %s_new(", type, id);
    for (int i = 0; i < dims - 1; i++)
        printf("%s %c, ", T, fs[i]);
    printf("%s %c", T, fs[dims-1]);
    printf(")\n");
    printf("{\n");
    printf("\treturn (%s) {\n", type);
    for (int i = 0; i < dims; i++)
        printf("\t\t.%c = %c,\n", fs[i], fs[i]);
    printf("\t};\n");
    printf("}\n");
    printf("\n");

    // v?_fill
    printf("%s %s_fill(%s k)\n", type, id, T);
    printf("{\n");
    printf("\treturn %s_new(", id);
    for (int i = 0; i < dims - 1; i++)
        printf("k, ");
    printf("k);\n");
    printf("}\n");
    printf("\n");

    // v?_add
    printf("%s %s_add(%s %c, %s %c)\n", type, id, type, ps[0], type, ps[1]);
    printf("{\n");
    for (int i = 0; i < dims; i++)
        printf("\t%c.%c += %c.%c;\n", ps[0], fs[i], ps[1], fs[i]);
    printf("\treturn %c;\n", ps[0]);
    printf("}\n");
    printf("\n");

    // v?_sub
    printf("%s %s_sub(%s %c, %s %c)\n", type, id, type, ps[0], type, ps[1]);
    printf("{\n");
    for (int i = 0; i < dims; i++)
        printf("\t%c.%c -= %c.%c;\n", ps[0], fs[i], ps[1], fs[i]);
    printf("\treturn %c;\n", ps[0]);
    printf("}\n");
    printf("\n");

    // v?_mul
    printf("%s %s_mul(%s %c, %s %c)\n", type, id, type, ps[0], type, ps[1]);
    printf("{\n");
    for (int i = 0; i < dims; i++)
        printf("\t%c.%c *= %c.%c;\n", ps[0], fs[i], ps[1], fs[i]);
    printf("\treturn %c;\n", ps[0]);
    printf("}\n");
    printf("\n");

    // v?_div
    printf("%s %s_div(%s %c, %s %c)\n", type, id, type, ps[0], type, ps[1]);
    printf("{\n");
    for (int i = 0; i < dims; i++)
        printf("\t%c.%c /= %c.%c;\n", ps[0], fs[i], ps[1], fs[i]);
    printf("\treturn %c;\n", ps[0]);
    printf("}\n");
    printf("\n");

    // v?_normal
    printf("%s %s_normal(%s %c)\n", type, id, type, ps[0]);
    printf("{\n");
    printf("\ti32 l = sizeof(%c.v) / sizeof(%c.v[0]);\n", ps[0], ps[0]);
    printf("\tfor (i32 i = 0; i < l; i++) {\n");
    printf("\t\tif (%c.v[i] != 0.0f) {\n", ps[0]);
    printf("\t\t\ti32 j = (i + 1) %% l;\n");
    printf("\t\t\t%s n = %s_fill(0);\n", type, id);
    printf("\t\t\tn.v[i] = -a.v[j];\n");
    printf("\t\t\tn.v[j] = a.v[i];\n");
    printf("\t\t\treturn n;\n");
    printf("\t\t}\n");
    printf("\t}\n");
    printf("\treturn %s_fill(0);\n", id);
    printf("}\n");
    printf("\n");

    // v?_scale
    printf("%s %s_scale(%s %c, %s k)\n", type, id, type, ps[0], T);
    printf("{\n");
    for (int i = 0; i < dims; i++)
        printf("\t%c.%c *= k;\n", ps[0], fs[i]);
    printf("\treturn %c;\n", ps[0]);
    printf("}\n");
    printf("\n");

    // TODO: rotate for 3/4 dimensional vectors?
    // v?_rotate
    if (dims == 2) {
        printf("%s %s_rotate(%s %c, %s angle)\n", type, id, type, ps[0], T);
        printf("{\n");
        printf("\tf32 s_angle = sinf(angle);\n");
        printf("\tf32 c_angle = cosf(angle);\n");
        printf("\treturn %s_new(%c.%c * c_angle - %c.%c * s_angle, %c.%c * s_angle + %c.%c * c_angle);\n", id, ps[0], fs[0], ps[0], fs[1], ps[0], fs[0], ps[0], fs[1]);
        printf("}\n");
        printf("\n");
    }

    // v?_floor
    printf("%s %s_floor(%s %c)\n", type, id, type, ps[0]);
    printf("{\n");
    for (int i = 0; i < dims; i++)
        printf("\t%c.%c = floor(%c.%c);\n", ps[0], fs[i], ps[0], fs[i]);
    printf("\treturn %c;\n", ps[0]);
    printf("}\n");
    printf("\n");

    // v?_lerp
    printf("%s %s_lerp(%s %c, %s %c, %s t)\n", type, id, type, ps[0], type, ps[1], type);
    printf("{\n");
    for (int i = 0; i < dims; i++)
        printf("\t%c.%c += (%c.%c - %c.%c) * t.%c;\n", ps[0], fs[i], ps[1], fs[i], ps[0], fs[i], fs[i]);
    printf("\treturn %c;\n", ps[0]);
    printf("}\n");
    printf("\n");

    // v?_unit
    printf("%s %s_unit(%s %c)\n", type, id, type, ps[0]);
    printf("{\n");
    printf("\tif (%s_zero(%c)) {\n", id, ps[0]);
    printf("\t\treturn %c;\n", ps[0]);
    printf("\t}\n");
    printf("\n");
    printf("\treturn %s_scale(%c, 1.0f / %s_len(%c));\n", id, ps[0], id, ps[0]);
    printf("}\n");
    printf("\n");

    // v?_square_len
    printf("f32 %s_square_len(%s %c)\n", id, type, ps[0]);
    printf("{\n");
    printf("\treturn ");
    for (int i = 0; i < dims - 1; i++)
        printf("%c.%c * %c.%c + ", ps[0], fs[i], ps[0], fs[i]);
    printf("%c.%c * %c.%c;\n", ps[0], fs[dims-1], ps[0], fs[dims-1]);
    printf("}\n");
    printf("\n");

    // v?_len
    printf("f32 %s_len(%s %c)\n", id, type, ps[0]);
    printf("{\n");
    printf("\treturn sqrt(%s_square_len(%c));\n", id, ps[0]);
    printf("}\n");
    printf("\n");

    // v?_dot_product
    printf("f32 %s_dot_product(%s %c, %s %c)\n", id, type, ps[0], type, ps[1]);
    printf("{\n");
    printf("\treturn ");
    for (int i = 0; i < dims - 1; i++)
        printf("%c.%c * %c.%c + ", ps[0], fs[i], ps[0], fs[i]);
    printf("%c.%c * %c.%c;\n", ps[0], fs[dims-1], ps[0], fs[dims-1]);
    printf("}\n");
    printf("\n");
}

typedef char           i8;
typedef short          i16;
typedef int            i32;
typedef long           i64;

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef unsigned long  u64;

typedef float          f32;
typedef double         f64;

#define STR(x) #x

int main(void)
{
    include_math();
    generate_types();

    vector_decl(STR(f32), 2);
    vector_decl(STR(i16), 4);

    implementation_guard_start();
    vector_impl(STR(f32), 2);
    vector_impl(STR(i16), 4);
    implementation_guard_end();

    return 0;
}
