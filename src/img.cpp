#include "../include/img.h"
#include <SDL3/SDL_render.h>

// ==================== methodes RenderedTexture ====================

RenderedTexture::RenderedTexture() {
  texture = NULL;
  imgWidth = 0;
  imgHeight = 0;
}

RenderedTexture::RenderedTexture(SDL_Renderer *renderer, std::string path) {
  LoadTexture(renderer, path);
  imgWidth = texture->w;
  imgHeight = texture->h;
}

SDL_Texture *RenderedTexture::getTexture() const { return texture; }

void RenderedTexture::getSize(int *w, int *h) const {
  *w = imgWidth;
  *h = imgHeight;
}

int RenderedTexture::getWidth() const { return imgWidth; }

int RenderedTexture::getHeight() const { return imgHeight; }

void RenderedTexture::free() {
  if (texture != NULL) {
    SDL_DestroyTexture(texture);
    texture = NULL;
    imgWidth = 0;
    imgHeight = 0;
  }
}

void RenderedTexture::LoadTexture(SDL_Renderer *renderer, std::string path) {
  SDL_Surface *loadedSurface = IMG_Load(path.c_str());

  if (loadedSurface == NULL) {
    SDL_Log("Failed to load image: %s\n", path.c_str());
  }

  texture = SDL_CreateTextureFromSurface(renderer, loadedSurface);

  SDL_DestroySurface(loadedSurface);
  loadedSurface = NULL;

  imgWidth = texture->w;
  imgHeight = texture->h;
}

void RenderedTexture::LoadTextureFromTexte(SDL_Renderer *renderer,
                                           size_t lenght, SDL_Color textColor,
                                           TTF_Font *font, std::string text) {
  free();

  SDL_Surface *surface =
      TTF_RenderText_Solid(font, text.c_str(), lenght, textColor);

  if (!surface) {
    std::cout << "Couldn't create text from: " << text << std::endl;
  }

  texture = SDL_CreateTextureFromSurface(renderer, surface);

  if (!texture) {
    std::cout << "Couldn't create texture from: " << text << std::endl;
  }

  SDL_DestroySurface(surface);
}

void RenderedTexture::draw(SDL_Renderer *renderer, const SDL_FRect *drect,
                           const SDL_FRect *srect, const SDL_FlipMode flip,
                           const SDL_FPoint *center, const double angle) {
  SDL_RenderTextureRotated(renderer, texture, srect, drect, angle, center,
                           flip);
}

RenderedTexture::~RenderedTexture() { SDL_DestroyTexture(texture); }

// ==================== methodes SpriteSheet ====================

SpriteSheet::SpriteSheet() {
  texture = NULL;
  tile = {0, 0, 0, 0};
  tileSize = 0;
}

SpriteSheet::SpriteSheet(SDL_Renderer *renderer, std::string path, int size) {
  LoadTexture(renderer, path);

  tileSize = size;
  totalTileX = imgWidth / tileSize;
  totalTileY = imgHeight / tileSize;

  tile.x = 0;
  tile.y = 0;
  tile.w = size;
  tile.h = size;
}

void SpriteSheet::AddAnim(std::string newName, Animation newAnim) {
  animList[newName] = newAnim;
}

std::vector<std::string> SpriteSheet::GetAnimNameList() {
  std::vector<std::string> nameList;

  for (std::map<std::string, Animation>::iterator i = animList.begin();
       i != animList.end(); i++) {
    nameList.push_back(i->first);
  }

  return nameList;
}

Animation *SpriteSheet::GetAnimByName(std::string name) {
  return &(animList[name]);
}

SDL_FRect SpriteSheet::getTile(int idTile) {
  tile.x = (idTile % totalTileX) * tileSize;
  tile.y = (idTile / totalTileX) * tileSize;

  return tile;
}

void SpriteSheet::draw(SDL_Renderer *renderer, SDL_FRect *drect, int id,
                       Scale scale, const SDL_FlipMode flip,
                       const SDL_FPoint *center, const double angle) {
  tile.x = (id % totalTileX) * tileSize;
  tile.y = (id / totalTileX) * tileSize;
  tile.w = tileSize * scale.x;
  tile.h = tileSize * scale.y;

  SDL_RenderTextureRotated(renderer, texture, &tile, drect, angle, center,
                           flip);
}

SpriteSheet::~SpriteSheet() { SDL_DestroyTexture(texture); }
