/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* FSi_FindPathCommand from https://github.com/aricloverEXTRA/PartnersInTimeDECOMP src/nitro/fs/fs_command.c (license: none),
 * reused by tools/donor_match.py */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef u16 Func020fe6fcThreadQueue;
typedef struct Func020fe6fcFile Func020fe6fcFile;
typedef struct Func020fe6fcArchive Func020fe6fcArchive;
typedef struct Func020fe6fcLink {
    struct Func020fe6fcLink *previous;
    struct Func020fe6fcLink *next;
} Func020fe6fcLink;
typedef struct Func020fe6fcFileId {
    Func020fe6fcArchive *archive;
    u32 id;
} Func020fe6fcFileId;
typedef struct Func020fe6fcDirPos {
    Func020fe6fcArchive *archive;
    u16 directory;
    u16 index;
    u32 position;
} Func020fe6fcDirPos;
typedef struct Func020fe6fcGetPathArgs {
    char *buffer;
    u32 capacity;
    u16 length;
    u16 directory;
} Func020fe6fcGetPathArgs;
typedef struct Func020fe6fcDirEntry {
    union {
        Func020fe6fcDirPos directory;
        Func020fe6fcFileId file;
    } entry;
    int is_directory;
    u32 name_length;
    char name[128];
} Func020fe6fcDirEntry;
typedef int (*Func020fe6fcArchiveIo)(Func020fe6fcArchive *archive, void *buffer, u32 offset, u32 size);
typedef int (*Func020fe6fcArchiveProc)(Func020fe6fcFile *file, int command);
struct Func020fe6fcArchive {
    u32 name;
    Func020fe6fcArchive *next;
    Func020fe6fcArchive *previous;
    Func020fe6fcThreadQueue sync_queue;
    Func020fe6fcThreadQueue suspend_queue;
    u32 flags;
    Func020fe6fcLink commands;
    u32 base;
    u32 fat;
    u32 fat_size;
    u32 fnt;
    u32 fnt_size;
    u32 original_fat;
    u32 original_fnt;
    void *table_buffer;
    Func020fe6fcArchiveIo read;
    Func020fe6fcArchiveIo write;
    Func020fe6fcArchiveIo table_read;
    Func020fe6fcArchiveProc procedure;
    u32 procedure_mask;
};
struct Func020fe6fcFile {
    Func020fe6fcLink link;
    Func020fe6fcArchive *archive;
    u32 flags;
    int command;
    int result;
    Func020fe6fcThreadQueue queue;
    u16 unk_1A;
    union {
        struct {
            u32 id;
            s32 top;
            s32 bottom;
            s32 position;
        } file;
        struct {
            Func020fe6fcDirPos position;
            u32 parent;
        } directory;
    } property;
    union {
        u32 words[6];
        Func020fe6fcFileId file_id;
        Func020fe6fcDirPos directory;
        struct {
            void *buffer;
            u32 size;
            u32 length;
        } io;
        struct {
            u32 top;
            u32 bottom;
            u32 id;
        } direct;
        struct {
            Func020fe6fcDirEntry *entry;
            int skip_name;
        } read_directory;
        Func020fe6fcGetPathArgs get_path;
        struct {
            Func020fe6fcDirPos directory;
            const char *path;
            int find_directory;
            void *output;
        } path;
    } argument;
};
extern int func_020fec78(Func020fe6fcFile *file, int command);
extern int func_020fe6fc(Func020fe6fcFile *file);
extern int func_020feb94(Func020fe6fcFile *file, u32 directory);
extern int func_020feb30(const u8 *left, const u8 *right, int length);
int func_020fec78(Func020fe6fcFile *file, int command);
int func_020feb94(Func020fe6fcFile *file, u32 directory);
int func_020feb30(const u8 *left, const u8 *right, int length);
static inline int FSi_IsPathCharacter(u32 character) {
    int valid = 0;
    if (character && character != '/' && character != '\\') {
        valid = 1;
    }
    return valid;
}
int func_020fe6fc(Func020fe6fcFile *file) {
    Func020fe6fcDirEntry entry;
    int find_directory = file->argument.path.find_directory;
    const u8 *path     = (const u8 *) file->argument.path.path;
    func_020fec78(file, 2);
    while (*path) {
        int directory;
        int length;
        for (length = 0; FSi_IsPathCharacter(directory = path[length]); ++length) {
        }
        if (directory || find_directory) {
            directory = 1;
        }
        if (!length) {
            return 1;
        }
        if (*path == '.') {
            if (length == 1) {
                ++path;
                goto advance;
            }
            if ((length == 2) & (path[1] == '.')) {
                if (file->property.directory.position.directory) {
                    func_020feb94(file, file->property.directory.parent);
                }
                path += 2;
                goto advance;
            }
        }
        if (length > 127) {
            return 1;
        }
        file->argument.read_directory.entry     = &entry;
        file->argument.read_directory.skip_name = 0;
        do {
            if (func_020fec78(file, 3)) {
                return 1;
            }
        } while (directory != entry.is_directory || length != entry.name_length ||
                 func_020feb30(path, (const u8 *) entry.name, length));
        if (directory) {
            file->argument.directory = entry.entry.directory;
            path += length;
            func_020fec78(file, 2);
        } else {
            if (find_directory) {
                return 1;
            }
            *(Func020fe6fcFileId *) file->argument.path.output = entry.entry.file;
            return 0;
        }
    advance:
        path += *path != 0;
    }
    if (!find_directory) {
        return 1;
    }
    *(Func020fe6fcDirPos *) file->argument.path.output = file->property.directory.position;
    return 0;
}
