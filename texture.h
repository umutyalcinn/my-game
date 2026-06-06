#ifndef TEXTURE_H_
#define TEXTURE_H_

typedef struct {
    unsigned int id;
    int width;
    int height;
    int nrChannels;
    // TODO: we free after uploading image data to gpu. We might do something more clever later.
    // unsigned char *data;
} Texture;

void load_texture_from_file (Texture *texture, const char* file_path);

#endif
