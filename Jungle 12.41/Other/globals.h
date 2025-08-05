#pragma once

class Playlists {
public:
    bool bSolos = true;
    bool bDuos = false;

    class Arena {
    public:
        bool bSolos = false;
    } Arena;
};

class Settings {
public:
    bool bLategame = true;
    bool bInfiniteMaterials = true;
    bool bReady = false;
    int Port = 7777;
};



inline Playlists PlaylistInfo;
inline Settings SettingsInfo;
