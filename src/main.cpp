/* Headers */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <string>

/* Constants */
constexpr int kScreenWidth 	{ 640 };
constexpr int kScreenHeight { 480 };
	
/* Class Prototypes */
class LTexture
{
public:
	//Initializes texture variables
	LTexture();
	
	//Cleans up texture variables
	~LTexture();
	
	//Loads texture from disk
	bool loadFromFile( std::string path );
	
	//Cleans up texture
	void destroy();
	
	//Draws texture
	void render( float x, float y );
	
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
SDL_Window*  gWindow{ nullptr };	//Window to render to
SDL_Renderer* gRenderer{ nullptr };	//Renderer to draw to window
LTexture gPngTexture;				//PNG image we will render to

/* Class Implementations */
LTexture::LTexture():
	//Initialize texture variables
	mTexture{ nullptr },
	mWidth	{ 0 },
	mHeight	{ 0 }
	{
		
	}
	
LTexture::~LTexture()
{
	//Clean up texture
	destroy();
}

LTexture::loadFromFile( std::string path )
{
	//Clean up texture if it already exists
	destroy();
	
	//Load surfaces
	SDL_Surface* loadedSurface = IMG_Load( path.c_str() );
	if( loadedSurface == nullptr )
	{
		SDL_Log( "Unable to load image %s. SDL_image error: %s\n", path.c_str(), SDL_GetError() )
	}
	else
	{
		//Create texture from surface
		mTexture = SDL_CreateTextureFromSurface( gRenderer, loadedSurface );
		if( mTexture == nullptr)
		{
			SDL_Log( "Unable to create texture from loaded pixels. SDL error: %s\n", SDL_GetError() );
		}
		else
		{
			//Get image dimensions
			mWidth = loadedSurface->w;
			mHeight = loadedSurface->d;
		}
		
		//Clean up loaded surface
		SDL_DestroySurface( loadedSurface );
	}
	
	//Return success if texture loaded
	return mTexture != nullptr;
}

/* Function Implementations */
bool init()
{
	// initialization flag
	bool success{ true };
	
	// initialize SDL video subsystem
	if( SDL_Init( SDL_INIT_VIDEO ) == false)
	{
		SDL_Log( "SDL could not initialize. SDL error: %s\n", SDL_GetError() );
		success = false;
	}
	else
	{
		// create window
		if( gWindow = SDL_CreateWindow( "SDL3 Tutorial: Hello SDL3", kScreenWidth, kScreenHeight, 0 ); gWindow == nullptr )
		{
			SDL_Log( "Window could not be created. SDL error %s\n", SDL_GetError() );
		}
		else
		{
			// get window surface
			gScreenSurface = SDL_GetWindowSurface( gWindow );
		}
	}
	
	return success;
}

bool loadMedia()
{
	// file loading flag
	bool success{ true };
	
	// load splash image
	std::string imagePath{ "assets/images/hello-sdl3.bmp" };
	if( gHelloWorld = SDL_LoadBMP( imagePath.c_str() ); gHelloWorld == nullptr )
	{
		SDL_Log( "Unable to load image %s! SDL error: %s\n", imagePath.c_str(), SDL_GetError );
		success = false;
	}
	
	return success;
}

void close()
{
	// clean up surface
	SDL_DestroySurface( gHelloWorld );
	gHelloWorld = nullptr;
	
	// destroy window
	SDL_DestroyWindow( gWindow );
	gWindow = nullptr;
	gScreenSurface = nullptr;
	
	// quit SDL subsystems
	SDL_Quit();
}

int main(int argc, char *argv[])
{
	// final exit code
	int exitCode{ 0 };
	
	// initialize
	if( init() == false )
	{
		SDL_Log( "Unable to initialize program.\n");
		exitCode = 1;
	}
	else
	{
		// load media
		if( loadMedia() == false )
		{
			SDL_Log( "Unable to load media.\n");
			exitCode = 2;
		}
		else
		{
			// the quit flag
			bool quit{ false };
		
			// the event data
			SDL_Event e;
			SDL_zero( e );
			
			// main loop
			while( quit == false )
			{
				// get event data
				while( SDL_PollEvent( &e ) == true )
				{
					if( e.type == SDL_EVENT_QUIT )
					{
						// end main loop
						quit = true;
					}
				}
				
				// fill surface with white
				SDL_FillSurfaceRect( gScreenSurface, nullptr, SDL_MapSurfaceRGB( gScreenSurface, 0xFF, 0xFF, 0xFF ) );
				
				//Render image on screen
                SDL_BlitSurface( gHelloWorld, nullptr, gScreenSurface, nullptr );

                //Update the surface
                SDL_UpdateWindowSurface( gWindow );
			}
		}
	}
	
	//Clean up
    close();

    return exitCode;
}