/* Headers */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <string>

/* Constants */
constexpr int kScreenWidth 	{640};
constexpr int kScreenHeight {480};
	
/* Class Prototypes */
class LTexture
{
public:
	//Initializes texture variables
	LTexture();
	
	//Cleans up texture variables
	~LTexture();
	
	//Loads texture from disk
	bool loadFromFile(std::string path);
	
	//Cleans up texture
	void destroy();
	
	//Draws texture
	void render(float x, float y);
	
	//Gets texture attributes
	int getWidth();
	int getHeight();
	bool isLoaded();
	
private:
	//Contains texture data
	SDL_Texture* mTexture;
	
	//Texture dimensions
	int mWidth;
	int mHeight;
};

/* Function Prototypes */
bool init();
bool loadMedia();
void close();

/* Global Variables */
SDL_Window*  gWindow{nullptr};	//Window to render to
SDL_Renderer* gRenderer{nullptr};	//Renderer to draw to window
LTexture gPngTexture;				//PNG image we will render to

/* Class Implementations */
LTexture::LTexture():
	//Initialize texture variables
	mTexture{nullptr},
	mWidth	{0},
	mHeight	{0}
	{
		
	}
	
LTexture::~LTexture()
{
	//Clean up texture
	destroy();
}

bool LTexture::loadFromFile(std::string path)
{
	//Clean up texture if it already exists
	destroy();
	
	//Load surfaces
	SDL_Surface* loadedSurface = IMG_Load(path.c_str());
	if(loadedSurface == nullptr)
	{
		SDL_Log("Unable to load image %s. SDL_image error: %s\n", path.c_str(), SDL_GetError());
	}
	else
	{
		//Create texture from surface
		mTexture = SDL_CreateTextureFromSurface(gRenderer, loadedSurface);
		if(mTexture == nullptr)
		{
			SDL_Log("Unable to create texture from loaded pixels. SDL error: %s\n", SDL_GetError());
		}
		else
		{
			//Get image dimensions
			mWidth = loadedSurface->w;
			mHeight = loadedSurface->h;
		}
		
		//Clean up loaded surface
		SDL_DestroySurface(loadedSurface);
	}
	
	//Return success if texture loaded
	return mTexture != nullptr;
}

void LTexture::destroy()
{
	//Clean up texture
	SDL_DestroyTexture(mTexture);
	mTexture = nullptr;
	mWidth = 0;
	mHeight = 0;
}

void LTexture::render(float x, float y)
{
	//Set texture position
	SDL_FRect dstRect{x, y, static_cast<float>(mWidth), static_cast<float>(mHeight)};
	
	//Render texture
	SDL_RenderTexture(gRenderer, mTexture, nullptr, &dstRect);
}

int LTexture::getWidth()
{
	return mWidth;
}

int LTexture::getHeight()
{
	return mHeight;
}

bool LTexture::isLoaded()
{
	return mTexture != nullptr;
}

/* Function Implementations */
bool init()
{
	// initialization flag
	bool success{true};
	
	// initialize SDL video subsystem
	if(SDL_Init(SDL_INIT_VIDEO) == false)
	{
		SDL_Log("SDL could not initialize. SDL error: %s\n", SDL_GetError());
		success = false;
	}
	else
	{
		//Create window with renderer
		if(SDL_CreateWindowAndRenderer("SDL3 Tutorial", kScreenWidth, kScreenHeight, 0, &gWindow, &gRenderer) == false)
		{
			SDL_Log("Window could not be created. SDL error %s\n", SDL_GetError());
			success = false;
		}
	}
	
	return success;
}

bool loadMedia()
{
	// file loading flag
	bool success{true};
	
	// load splash image
	if(gPngTexture.loadFromFile("assets/images/loaded.png") == false)
	{
		SDL_Log("Unable to load png image\n");
		success = false;
	}
	
	return success;
}

void close()
{
	// clean up texture
	gPngTexture.destroy();
	
	// destroy window
	SDL_DestroyRenderer(gRenderer);
	gRenderer = nullptr;
	SDL_DestroyWindow(gWindow);
	gWindow = nullptr;
	
	// quit SDL subsystems
	SDL_Quit();
}

int main(int argc, char *argv[])
{
	// final exit code
	int exitCode{0};
	
	// initialize
	if(init() == false)
	{
		SDL_Log("Unable to initialize program.\n");
		exitCode = 1;
	}
	else
	{
		// load media
		if(loadMedia() == false)
		{
			SDL_Log("Unable to load media.\n");
			exitCode = 2;
		}
		else
		{
			// the quit flag
			bool quit{false};
		
			// the event data
			SDL_Event e;
			SDL_zero(e);
			
			// main loop
			while(quit == false)
			{
				// get event data
				while(SDL_PollEvent(&e) == true)
				{
					if(e.type == SDL_EVENT_QUIT)
					{
						// end main loop
						quit = true;
					}
				}
				
				// fill background with white
				SDL_SetRenderDrawColor(gRenderer, 0xFF, 0xFF, 0xFF, 0xFF);
				SDL_RenderClear(gRenderer);
				
				//Render image on screen
                gPngTexture.render(0.f, 0.f);

                //Update the surface
                SDL_RenderPresent(gRenderer);
			}
		}
	}
	
	//Clean up
    close();

    return exitCode;
}