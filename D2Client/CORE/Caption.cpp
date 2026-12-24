#include "../D2Client.h"

int gnScreenWidth = 640;
int gnScreenHeight = 480;
int gnWindowWidth = 640;
static char sgszHellCaption[] = "D2Client.dll";
extern const char *const gpszHellCaption = sgszHellCaption;
int gnViewWidth = gnScreenWidth;
int gnVisibleHeight = gnScreenHeight - 40;
int gnResolution = 0;
HINSTANCE sghInstance = NULL;
HACCEL sghLngAccel = NULL;
