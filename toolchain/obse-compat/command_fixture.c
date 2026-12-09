/* A minimal 32-bit OBSE plugin, compiled only for the offline compatibility tests. */
typedef unsigned int UInt32;
typedef unsigned short UInt16;
typedef unsigned char Bool;

typedef Bool (__cdecl *Execute)(
    void *params, void *script_data, void *reference, void *container,
    void *script, void *event_list, double *result, UInt32 *offset);

typedef struct {
    const char *name;
    const char *alias;
    UInt32 opcode;
    const char *help;
    UInt16 needs_reference;
    UInt16 num_params;
    void *params;
    Execute execute;
    void *parse;
    void *eval;
    UInt32 flags;
} CommandInfo;

typedef struct {
    UInt32 info_version;
    const char *name;
    UInt32 version;
} PluginInfo;

typedef struct {
    UInt32 obse_version;
    UInt32 oblivion_version;
    UInt32 editor_version;
    UInt32 is_editor;
    Bool (__cdecl *register_command)(CommandInfo *);
    void (__cdecl *set_opcode_base)(UInt32);
} OBSEInterface;

/* MSVC references this CRT marker from functions that use floating point. */
int _fltused;
static int queried_version;

static Bool __cdecl ReadValue(void *params, void *script_data, void *reference,
    void *container, void *script, void *event_list, double *result, UInt32 *offset)
{
    *result = queried_version * 1.5 - 0.25;
    return 1;
}

static CommandInfo value_command = {
    "ReadFixtureValue", "", 0, "Compute a value from the queried OBSE version.",
    0, 0, 0, ReadValue, 0, 0, 0
};

int __stdcall DllMain(void *module, UInt32 reason, void *reserved)
{
    return 1;
}

__declspec(dllexport) Bool __cdecl OBSEPlugin_Query(const OBSEInterface *obse, PluginInfo *info)
{
    info->info_version = 1;
    info->name = "CompatibilityFixture";
    info->version = 7;
    queried_version = obse->obse_version;
    return !obse->is_editor && obse->oblivion_version == 0x010201a0 && queried_version >= 19;
}

__declspec(dllexport) Bool __cdecl OBSEPlugin_Load(const OBSEInterface *obse)
{
    obse->set_opcode_base(0x2a00);
    return obse->register_command(&value_command);
}
