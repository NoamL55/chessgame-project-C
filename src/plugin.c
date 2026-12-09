#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "chesslib.h"

static Plugin plugins[MAX_PLUGINS];
static int count = 0;

/* Plugins de mise en place : ils modifient le plateau apres l'initialisation. */
static void *setupHandles[MAX_PLUGINS];
static PluginSetupFunc setups[MAX_PLUGINS];
static int setupCount = 0;

int loadPlugin(const char *path)
{
    void *handle = NULL;
    PluginNameFunc name = NULL;
    PluginSymbolFunc symbol = NULL;
    PluginMoveFunc move = NULL;
    PluginStartFunc start = NULL;
    PluginSetupFunc setup = NULL;
    Plugin *plugin = NULL;
    int i;

    if ((handle = dlopen(path, RTLD_NOW)) == NULL) {
        fprintf(stderr, "Erreur d'ouverture du plugin \"%s\"\n%s\n", path, dlerror());
        return 0;
    }

    /* Plugin de mise en place (ex : position aleatoire) : il definit pluginSetup. */
    setup = (PluginSetupFunc)dlsym(handle, "pluginSetup");
    if (setup != NULL) {
        if (setupCount >= MAX_PLUGINS) {
            fprintf(stderr, "Trop de plugins de mise en place, \"%s\" ignore\n", path);
            dlclose(handle);
            return 0;
        }
        setupHandles[setupCount] = handle;
        setups[setupCount] = setup;
        setupCount++;
        printf("Plugin de mise en place charge : %s\n", path);
        return 1;
    }

    if (count >= MAX_PLUGINS) {
        fprintf(stderr, "Trop de plugins (max %d), \"%s\" ignore\n", MAX_PLUGINS, path);
        dlclose(handle);
        return 0;
    }

    name = (PluginNameFunc)dlsym(handle, "pluginName");
    symbol = (PluginSymbolFunc)dlsym(handle, "pluginSymbol");
    move = (PluginMoveFunc)dlsym(handle, "pluginMove");

    if (name == NULL || symbol == NULL || move == NULL) {
        fprintf(stderr, "Plugin \"%s\" invalide : il doit definir pluginName, pluginSymbol et pluginMove\n", path);
        dlclose(handle);
        return 0;
    }

    for (i = 0; i < count; i++) {
        if (plugins[i].symbol == symbol()) {
            fprintf(stderr, "Plugin \"%s\" ignore : symbole '%c' deja utilise\n", path, symbol());
            dlclose(handle);
            return 0;
        }
    }

    plugin = &plugins[count];
    plugin->handle = handle;
    plugin->name = name();
    plugin->symbol = symbol();
    plugin->move = move;
    plugin->startCount = 0;

    /* pluginStart est facultatif : sans lui, la piece n'est pas placee au depart. */
    start = (PluginStartFunc)dlsym(handle, "pluginStart");
    if (start != NULL) {
        plugin->startCount = start(plugin->start, MAX_PLUGIN_START);
        if (plugin->startCount < 0) {
            plugin->startCount = 0;
        }
        if (plugin->startCount > MAX_PLUGIN_START) {
            plugin->startCount = MAX_PLUGIN_START;
        }
    }

    count++;
    printf("Plugin charge : %s (%c)\n", plugin->name, plugin->symbol);

    return 1;
}

void unloadPlugins(void)
{
    int i;

    for (i = 0; i < count; i++) {
        dlclose(plugins[i].handle);
        plugins[i].handle = NULL;
    }
    count = 0;

    for (i = 0; i < setupCount; i++) {
        dlclose(setupHandles[i]);
        setupHandles[i] = NULL;
        setups[i] = NULL;
    }
    setupCount = 0;
}

int pluginCount(void)
{
    return count;
}

int isPluginType(PieceType type)
{
    return (int)type > KING && (int)type <= KING + count;
}

const Plugin *getPlugin(PieceType type)
{
    if (!isPluginType(type)) {
        return NULL;
    }
    return &plugins[type - KING - 1];
}

PieceType pluginType(int index)
{
    return (PieceType)(KING + 1 + index);
}

void placePluginPieces(Piece **board)
{
    Position square;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        for (j = 0; j < plugins[i].startCount; j++) {
            square = plugins[i].start[j];

            if (square.column < 'A' || square.column > 'H'
                || square.row < 1 || square.row > BOARD_SIZE) {
                continue;
            }

            /* Case cote blancs. */
            board[square.row - 1][square.column - 'A'].type = pluginType(i);
            board[square.row - 1][square.column - 'A'].color = WHITE;

            /* Case miroir cote noirs. */
            board[BOARD_SIZE - square.row][square.column - 'A'].type = pluginType(i);
            board[BOARD_SIZE - square.row][square.column - 'A'].color = BLACK;
        }
    }
}

void applyPluginSetups(Piece **board)
{
    int i;

    for (i = 0; i < setupCount; i++) {
        setups[i](board);
    }
}