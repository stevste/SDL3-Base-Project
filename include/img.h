#pragma once

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <cstdlib>
#include <iostream>
#include <map>
#include <vector>

#define DEFAULT_SCALE {1, 1}

typedef struct Scale Scale;
struct Scale {
  int x;
  int y;
};

typedef struct Animation Animation;
struct Animation {
  Scale scale;
  int startID;
  int lenght;
  int repeatFrame;
  float speed;
};

class RenderedTexture {
public:
  RenderedTexture();
  RenderedTexture(SDL_Renderer *renderer, std::string path);
  virtual ~RenderedTexture();

  SDL_Texture *getTexture() const;
  void getSize(int *w, int *h) const;
  int getWidth() const;
  int getHeight() const;

  void LoadTexture(SDL_Renderer *renderer, std::string path);
  void LoadTextureFromTexte(SDL_Renderer *renderer, size_t lenght,
                            SDL_Color textColor, TTF_Font *font,
                            std::string text = "Lorem Ipsum");
  void free();
  virtual void draw(SDL_Renderer *renderer, const SDL_FRect *drect,
                    const SDL_FRect *srect,
                    const SDL_FlipMode flip = SDL_FLIP_NONE,
                    const SDL_FPoint *center = NULL, const double angle = 0.0);

protected:
  SDL_Texture *texture;
  int imgWidth;
  int imgHeight;
};

class SpriteSheet : public RenderedTexture {
public:
  SpriteSheet();
  SpriteSheet(SDL_Renderer *renderer, std::string path, int size);
  virtual ~SpriteSheet();

  void AddAnim(std::string newName, Animation newAnim);
  std::vector<std::string> GetAnimNameList();
  Animation *GetAnimByName(std::string name);

  SDL_FRect getTile(int idTile);

  virtual void draw(SDL_Renderer *renderer, SDL_FRect *drect, int id,
                    Scale scale, const SDL_FlipMode flip = SDL_FLIP_NONE,
                    const SDL_FPoint *center = NULL, const double angle = 0.0);

private:
  std::map<std::string, Animation> animList;
  SDL_FRect tile;
  int tileSize;
  int totalTileX, totalTileY;
};
