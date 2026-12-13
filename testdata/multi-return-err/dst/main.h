#pragma once
#include "so/builtin/builtin.h"
#include "sub/sub.h"

// -- Types --

typedef struct main_File main_File;
typedef struct main_Sprite main_Sprite;
typedef struct main_FileResult main_FileResult;
typedef struct main_SpriteResult main_SpriteResult;

typedef struct main_Reader {
    void* self;
    so_R_int_err (*Read)(void* self, so_int);
} main_Reader;

static inline so_R_int_err main_Reader_Read(main_Reader self, so_int buf) {
    return self.Read(self.self, buf);
}

// FileReader references FileResult before File is defined.
typedef struct main_FileReader {
    void* self;
    main_FileResult (*ReadFile)(void* self);
} main_FileReader;

// SpriteFactory is the only declaration returning Sprite,
// so SpriteResult comes from the interface method.
typedef struct main_SpriteFactory {
    void* self;
    main_SpriteResult (*NewSprite)(void* self);
} main_SpriteFactory;

// FileFactory references FileResult before File is defined.
typedef main_FileResult (*main_FileFactory)(void);

typedef struct main_File {
    so_int size;
} main_File;

typedef struct main_Sprite {
    so_int id;
} main_Sprite;

// -- Result types --

typedef struct main_FileResult {
    main_File val;
    so_Error err;
} main_FileResult;

typedef struct main_SpriteResult {
    main_Sprite val;
    so_Error err;
} main_SpriteResult;

static inline main_FileResult main_FileReader_ReadFile(main_FileReader self) {
    return self.ReadFile(self.self);
}

static inline main_SpriteResult main_SpriteFactory_NewSprite(main_SpriteFactory self) {
    return self.NewSprite(self.self);
}

// -- Functions and methods --
so_R_int_err main_File_Read(void* self, so_int buf);
