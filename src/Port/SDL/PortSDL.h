// Internal hooks between the SDL platform files.
#ifndef PORT_SDL_PORTSDL_H
#define PORT_SDL_PORTSDL_H

union SDL_Event;

namespace port
{
    // PumpEvents passes every event here before handling window events.
    void InputEvent(const SDL_Event& akEvent);
    void InputVirtualMouseLeft(bool down);
    // Audio internals shared by the OpenAL device and the music stream.
    bool AudioCheck(const char* apWhere);   // counts and logs an OpenAL error; false if there was one
    int AudioResampler();                   // AL_SOURCE_RESAMPLER_SOFT index of the linear resampler, or -1
    void MusicInit();                       // after the context exists
    void MusicShutdown();                   // before it is destroyed
}

#endif
