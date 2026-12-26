#pragma warning(disable : 4152)
#include <windows.h>
#include <bcrypt.h>
#include <psapi.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	uint32_t size;
	uint32_t version;
	void (*log)(const char* mod, const char* text);
	void (*on_tick)(void (*run)(void*), void* with);
	void* unused_18[14];
	void (*on_unload)(void (*run)(void*), void* with);
} Host;

#define NAME "lsi-bridge"

#define VERSION "1.2.0"

#define GAME_STAMP 1794606036u
#define GAME_IMAGE 184995840u

#define APPLY_PROMPT 0x506590u
#define DRAW_IN_WORLD 0xBB6ED0u
#define DRAW_IN_LIST 0xB1E6D0u
#define MAKE_IN_WORLD 0x27F4C90u
#define DRAW_FOCUS_WORLD 0x22D4CC0u
#define MAKE_FOCUS_WORLD 0x27F4E90u
#define DRAW_FOCUS 0x6FBE30u
#define RUN_PRESS 0x42D0F0u
#define END_ROWS 0x6FAEC0u
#define ADD_CHANGE 0xC1BB10u
#define DROP_CHANGE 0x17F70E0u
#define FIND_CHANGE 0x13CAC80u
#define TURN_VIEW 0x20CD2B0u
#define FIND_POINT 0x4FA06B0u
#define FIND_TEXT 0x37580D0u
#define LOCK 0x4B40u
#define UNLOCK 0x4D9DAB0u
#define TEXT_LOCK 0xAB444B8u
#define HOLD_KIND 0x61A50E0u
#define HOLD_KIND_2 0x61A51A0u
#define WHILE_KIND 0x61A5260u
#define COMMANDS (0xAB778D0u + 0x308)
#define COMMAND_SIZE 0x160
#define COMMAND_BUTTON 0x28
#define COMMAND_NAME 0x128
#define COMMAND_FLAGS 0x158
#define COMMAND_VALUES 0xD8
#define COMMAND_ON 0x115

#define MENU 0x74DD560u
#define MENU_SIZE 0x270
#define MENU_FOCUS 0x124
#define MENU_COUNT 0x13C
#define MENU_ROWS 0x140
#define MENU_POINT 0x228
#define MENU_ASIDE 0x248
#define MENU_SHOWN 0x254
#define MENU_PADDED 0x255
#define MENU_IN_WORLD 0x268
#define MENU_EMPTY 2
#define MENU_ROW 0x18
#define MENU_ROW_ON 0x11
#define SAY_WHAT 0x2329440u
#define SAY_TO 0x10
#define SAY_MENU 0x22
#define ROW_NUMBER 0x2A801E0u
#define FADE 0x2343500u
#define FADED 0x2343520u
#define FADE_SLOTS 0x61BDA70u
#define FADE_IS_OVER 0x45B8BCC7u
#define FADE_IS_IN 0x188
#define SET_ALPHA 0x194F690u
#define SHOW_PART 0x66A2E0u
#define FIND_TAB 0x5918F0u
#define TAB_BAR 0x1C8
#define BAR_FIRST 0x338
#define BAR_NOW 0x33C
#define PART_PARENT 0x70
#define PART_NAME 0x134
#define PART_WANTED 0x154
#define PART_ALPHA 0x157
#define PART_COUNT 0x16C
#define PART_PARTS 0x170
#define A_PANEL 0x3600e583u
#define A_CANVAS 0xd22f2fa3u
#define A_SCROLLER 0x45cba9cbu
#define A_STACK 0xeee92d9fu

enum { ON_ACTION, ON_WORLD, ON_LIST, ON_OLD_LIST, ON_MAKE, ON_FOCUS_LIST, ON_FOCUS_WORLD, ON_FOCUS_MAKE, ON_END, ON_TAP, ON_HOLD, ON_BUTTONS, ON_ROWS_END, ON_VIEW, ON_MENU, ON_SHOW, ON_SHOW_NEW, ON_SHOW_JUMP, ON_TAB, CALLS };
static const uint32_t CALL_AT[CALLS] = { 0x504791, 0x6FC1A1, 0x6FC1BF, 0x6FB31E, 0x6FC214, 0x6FBEE0, 0x6FBECC, 0x6FBF33, 0x6FAE80, 0x42CE23, 0x42CE64, 0x226128C, 0xCABDE9, 0x7A4689, 0x2329EC4, 0x66A9D0, 0x1CC01C9, 0x669EE1, 0x2A2F963 };

static uint8_t call_start(int which) { return which == ON_SHOW_JUMP ? 0x85 : 0xe8; }
static const uint32_t CALL_TO[CALLS] = { APPLY_PROMPT, DRAW_IN_WORLD, DRAW_IN_LIST, DRAW_IN_LIST, MAKE_IN_WORLD, DRAW_IN_LIST, DRAW_FOCUS_WORLD, MAKE_FOCUS_WORLD, DRAW_FOCUS, RUN_PRESS, RUN_PRESS, DRAW_IN_LIST, END_ROWS, TURN_VIEW, SAY_WHAT, SHOW_PART, SHOW_PART, SHOW_PART, FIND_TAB };

#define ACTION_CODE 0x24
#define WANT_VISIBLE 0xAF
#define PROMPT_SIZE 0xD00
#define PROMPT_COMMAND 0x30
#define PROMPT_COMMANDS 0x40
#define PROMPT_ATTACHED 0x60
#define ATTACHED_SIZE 0x60
#define PROMPT_HOW 0x70
#define PROMPT_ALPHA 0x110
#define PROMPT_FLAGS 0xC0
#define PROMPT_STATE 0x124
#define PROMPT_KEPT_OFF 0xBD8
#define FOCUS_PROMPT -0x18
#define PROMPT_WORDS 0xB50
#define WORDS_SIZE 16
#define PROMPT_WAY 0xC28
#define PROMPT_HOLD 0xC40
#define PROMPT_CODE 0xCB4
#define PROMPT_ICON 0xCC0
#define ABOUT_PLACE 0x88
#define ABOUT_BLIP 0x190

#define BLIPS 0x7BC6828u
#define BLIP_SIZE 0x150
#define BLIP_CHANGES 0x44
#define BLIP_AT 0xD0
#define BLIP_PICTURE 0x100
#define BLIP_FAR_BY 0x104
#define BLIP_NAME 0x140
#define BLIP_GOING 0x14A
#define CHANGES 0x999AA00u
#define REACH_KIND 0x619AD90u
#define LENS_PICTURE 0x21e94165u
#define NEVER_SEEN 0xd93c4636u

#define ROW_SIZE 0xE0
#define ROW_WORDS 0x1A
#define ROW_ICON 0xC0
#define ROW_COMMAND 0xD0
#define ROW_ODD 0xD4
#define PRESS_DONE 0x11
#define PRESS_PROGRESS 0x14
#define STILL 4
#define DONE 2
#define HOLD_MS 0x38
#define HOLD_SIZE 0x58
#define DRAWN_ID 0
#define DRAWN_PROGRESS 0x10

#define MOST_PROMPTS 64
#define MOST_TOLD 12
#define MOST_LENSES 32
#define MOST_FAR 8
#define LENS_AGAIN 100
#define LENS_NEAR 0.5f
#define MOST_ROWS 12
#define ROW_CODE 0xf0000000u
#define MOST_WORDS 48
#define MOST_READ 400
#define MOST_SEEN 1024
#define MOST_LINES 400
#define FULL 0.995f
#define FULL_FOR 3
#define OLD 1000

#define MARK "lsi_prompts "

#define MORE_MARK "lsi_prompts2 "

#define PRESS_MARK "lsi_press "
#define HIDE_MARK "lsi_hide "

#define GONE_MARK "|0|off"

#define MENU_MARK "lsi_menu "
#define MOST_CHOICES 60

#define MODS_MARK "lsi_mods "
#define MOST_MODS 32
#define MOD_NAME 40
#define MODS_EVERY 250
#define LOOK_EVERY 5000
#define DOWN_FOR 600
#define PRESS_NEAR 0.1f
#define MOST_HELD 4
#define TRAIL 32
#define FIRST_LABEL 0x53584D01u
#define LABELS 256

#define PAUSE 0xf64c9087u
#define MAP 0x780d2149u
#define AIM 0x044558e2u
#define PHONE 0x05fa5ba2u

#define CLOSE_LOOK 0x6ed830b6u
#define STICK_SPEED 900.0f
#define STICK_DEAD 0.25f
#define STICK_OWED 0.15f

static const uint32_t MAP_COMMANDS[] = { 0x8dddc16e, 0xb28245d7, 0x65678015, 0xf88f25be, 0xd0910414, 0x4ce9b3cb, 0xe4fbd04e, 0x11e590f1 };

typedef struct {
	uint8_t* prompt;
	uint64_t id;
	uint32_t code;
	int drawn;
	int shown, was_shown;
	int where;
	int in_world;
	int in_list;
	int loose;
	float progress, furthest;
	int full;
	float at[3];
	int kind;
	char button;
	uint32_t ms;
	int has_place;
	int in_corner;
	long trail[TRAIL][3];
	uint32_t trail_count;
	ULONGLONG refreshed;
	int was_down[2];
	int still[2];
	int is_told;
	uint32_t blip;
} Prompt;

enum { IN_WORLD, IN_LIST, IN_FOCUS };
static const char* const WHERE[] = { "in the world", "in the list", "as the focus" };

typedef struct {
	uint32_t name;
	int is_there, is_ours;
	int frames;
	ULONGLONG asked;
	uint32_t changes;
	float reach;
	float at[3], far_by;
	int is_beside;
} Lens;

static const Host* host;
static uint8_t* base;
static uint8_t* page;
static int32_t old_target[CALLS], new_target[CALLS];

static SRWLOCK lock = SRWLOCK_INIT;
static Prompt prompts[MOST_PROMPTS];
static uint32_t fresh[64];
static int fresh_count;
static char* label;
static size_t label_room;
static char* more_label;
static size_t more_room;
static char* mods_label;
static size_t mods_room;
typedef struct { HMODULE module; int started; char name[MOD_NAME * 3 + 1]; char hash[65]; } Mod;
static Mod mods[MOST_MODS];
static int mods_count;
static volatile LONG watch;
static uint32_t mods_told;
static ULONGLONG next_mod;
static char* menu_label;
static size_t menu_room;
static volatile LONG is_gone;

#define QUIET_FOR 1500
static int quiet = QUIET_FOR;
static uint32_t last_number = ~0u;
static int is_away(void) { return quiet >= QUIET_FOR; }
static volatile LONG is_on;
static uint8_t* volatile menu_panel;
static uint8_t menu_alpha;
static uint8_t* menu_type;
static volatile LONG menu_focus = -1;
static volatile LONG menu_done = -1;
typedef struct { char words[MOST_WORDS + 2]; uint8_t on; } Choice;
static Choice choices[MOST_CHOICES];
static int choices_count, choices_next;
static uint32_t menu_number;
static int menu_was_open;
static uint32_t press_label;
static uint32_t press_number;
static int press_heard;
static int is_ours;
typedef struct { int on; uint32_t code; float at[3]; ULONGLONG until; uint8_t* prompt; int was[2]; long place[3]; } Held;
static Held held[MOST_HELD];
static SRWLOCK pressing = SRWLOCK_INIT;
static uint32_t done_code;
static char news[128];
static int has_done;
static uint32_t told;
static int lines;
static uint32_t seen[MOST_SEEN];
static int seen_count;
static wchar_t host_folder[MAX_PATH];
static SRWLOCK mods_lock = SRWLOCK_INIT;
static SRWLOCK looking = SRWLOCK_INIT;
static ULONGLONG next_look;

static volatile LONG is_close;
static volatile LONG is_heard;
static SRWLOCK moving = SRWLOCK_INIT;
static float owed[2];
static float stick[2];
static LONGLONG stick_at;
static float mouse_total, stick_most;
static Lens lenses[MOST_LENSES];

static void say(const char* text) { host->log(NAME, text); }

static int press_kind(const uint8_t* prompt) {
	uint8_t* hold = *(uint8_t**)(prompt + PROMPT_HOLD);
	if (!hold) return *(uint32_t*)(prompt + PROMPT_WAY) == 2 ? 2 : 0;
	uint8_t* type = *(uint8_t**)hold;
	if (type == base + WHILE_KIND) return 3;
	return type == base + HOLD_KIND || type == base + HOLD_KIND_2 ? 1 : 2;
}

static int is_games(uint32_t code) { return code == PAUSE || code == MAP || code == AIM; }

static int is_taken(const Prompt* one) {
	return (one->in_world || one->in_list) && !is_games(one->code);
}

static int read_at(HANDLE process, const uint8_t* at, void* into, size_t count) {
	SIZE_T got = 0;
	return ReadProcessMemory(process, at, into, count, &got) && got == count;
}

static int is_known_game(HANDLE process, const uint8_t* at) {
	IMAGE_DOS_HEADER dos;
	IMAGE_NT_HEADERS64 nt;
	if (!read_at(process, at, &dos, sizeof dos) || dos.e_magic != IMAGE_DOS_SIGNATURE) return 0;
	if (dos.e_lfanew <= 0 || dos.e_lfanew > 0x1000) return 0;
	if (!read_at(process, at + dos.e_lfanew, &nt, sizeof nt) || nt.Signature != IMAGE_NT_SIGNATURE) return 0;
	if (nt.FileHeader.TimeDateStamp != GAME_STAMP || nt.OptionalHeader.SizeOfImage != GAME_IMAGE) return 0;
	for (int i = 0; i < CALLS; i++) {
		uint8_t call[5];
		int32_t to = (int32_t)(CALL_TO[i] - CALL_AT[i] - 5);
		if (!read_at(process, at + CALL_AT[i], call, 5) || call[0] != call_start(i) || memcmp(call + 1, &to, 4) != 0) return 0;
	}
	uint8_t* fades[2];
	return read_at(process, at + FADE_SLOTS, fades, sizeof fades) && fades[0] == at + FADE && fades[1] == at + FADED;
}

static uint8_t* find_game(HANDLE process) {
	MEMORY_BASIC_INFORMATION about;
	uint8_t* at = NULL;
	while (VirtualQueryEx(process, at, &about, sizeof about) == sizeof about) {
		if (about.State == MEM_COMMIT && about.BaseAddress == about.AllocationBase
			&& !(about.Protect & (PAGE_NOACCESS | PAGE_GUARD)) && is_known_game(process, about.BaseAddress))
			return about.BaseAddress;
		at = (uint8_t*)about.BaseAddress + about.RegionSize;
	}
	return NULL;
}

static uint8_t* take_page_near(void) {
	SYSTEM_INFO info;
	GetSystemInfo(&info);
	uintptr_t step = info.dwAllocationGranularity;
	uintptr_t end = ((uintptr_t)base + GAME_IMAGE + step - 1) & ~(step - 1);
	for (uintptr_t far_by = 0; far_by < 0x60000000; far_by += step) {
		uint8_t* got = VirtualAlloc((void*)(end + far_by), 0x1000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
		if (got) return got;
	}
	return NULL;
}

static Prompt* find_prompt(const uint8_t* prompt) {
	for (int i = 0; i < MOST_PROMPTS; i++)
		if (prompts[i].prompt == prompt) return &prompts[i];
	return NULL;
}

static long whole(float value) { return value > -2e7f && value < 2e7f ? lroundf(value) : 0; }

static uint8_t* find_told(uint32_t code, const long* at) {
	uint8_t* found = NULL;
	uint32_t least = TRAIL;
	for (int i = 0; i < MOST_PROMPTS; i++) {
		const Prompt* one = &prompts[i];
		if (!one->prompt || one->code != code) continue;
		for (uint32_t ago = 0; ago < least && ago < one->trail_count; ago++) {
			const long* told_at = one->trail[(one->trail_count - 1 - ago) % TRAIL];
			if (labs(told_at[0] - at[0]) > 1 || labs(told_at[1] - at[1]) > 1 || labs(told_at[2] - at[2]) > 1) continue;
			found = one->prompt;
			least = ago;
		}
	}
	return found;
}

static int is_meant(const Prompt* one, const Held* by) {
	if (by->prompt == one->prompt) return 1;

	const Prompt* meant = by->prompt ? find_prompt(by->prompt) : NULL;
	if (meant && meant->code == by->code && meant->shown) return 0;
	return one->has_place && fabsf(one->at[0] - by->at[0]) < PRESS_NEAR && fabsf(one->at[1] - by->at[1]) < PRESS_NEAR && fabsf(one->at[2] - by->at[2]) < PRESS_NEAR;
}

static Prompt* remember(uint8_t* prompt, uint32_t code) {
	ULONGLONG now = GetTickCount64();
	Prompt* one = find_prompt(prompt);
	if (one && one->code != code) memset(one, 0, sizeof *one);
	if (!one || !one->prompt) {

		one = &prompts[0];
		for (int i = 1; i < MOST_PROMPTS && one->prompt; i++)
			if (!prompts[i].prompt || prompts[i].refreshed < one->refreshed) one = &prompts[i];
		memset(one, 0, sizeof *one);
		one->prompt = prompt;
		one->code = code;
		one->progress = -1;
	}
	one->refreshed = now;
	return one;
}

static void on_action(uint8_t** slot, uint8_t* about, uint8_t* action, uint64_t rest) {
	int wanted = about[WANT_VISIBLE];
	uint32_t code = *(uint32_t*)(action + ACTION_CODE);
	((void (*)(void*, void*, void*, uint64_t))(base + APPLY_PROMPT))(slot, about, action, rest);
	uint8_t* prompt = *slot;
	if (!prompt) return;
	AcquireSRWLockExclusive(&lock);
	if (wanted || find_prompt(prompt)) remember(prompt, code)->blip = about[ABOUT_PLACE] == 2 ? *(uint32_t*)(about + ABOUT_BLIP) : 0;
	if (!wanted) { ReleaseSRWLockExclusive(&lock); return; }
	int known = 0;
	for (int i = 0; i < seen_count && !known; i++) known = seen[i] == code;
	if (!known && seen_count < MOST_SEEN) {
		seen[seen_count++] = code;
		if (fresh_count < 64) fresh[fresh_count++] = code;
	}
	ReleaseSRWLockExclusive(&lock);
}

static int take(uint8_t* prompt, const uint8_t* drawn, int shown, int where, int in_world) {
	AcquireSRWLockExclusive(&lock);
	Prompt* one = prompt ? find_prompt(prompt) : NULL;
	if (prompt && shown && (!one || one->code != *(uint32_t*)(prompt + PROMPT_CODE))) {
		one = remember(prompt, *(uint32_t*)(prompt + PROMPT_CODE));
		one->loose = 1;
	}
	int is_phone = one && one->code == PHONE && !(prompt[PROMPT_HOW] & 0x7f);
	if (one && shown && in_world) one->in_world = 1, one->in_list = 0;
	else if (one && shown && (where == IN_LIST || !one->in_world)) one->in_list = 1, one->in_world = 0;

	int ours = one && is_taken(one) && (press_kind(prompt) != 2 || one->in_list || is_phone);
	if (one && drawn) {
		one->id = *(uint64_t*)(drawn + DRAWN_ID);
		one->drawn = shown;
		one->where = where;
		one->progress = *(float*)(drawn + DRAWN_PROGRESS);
		if (one->progress > one->furthest) one->furthest = one->progress;
		if (one->progress >= FULL) one->full = FULL_FOR;
	}
	ReleaseSRWLockExclusive(&lock);
	return ours && is_on;
}

static void on_world(uint8_t* prompt, uint8_t* drawn, uint8_t shown) {
	if (take(prompt, drawn, shown, IN_WORLD, 1)) return;
	((void (*)(void*, void*, uint8_t))(base + DRAW_IN_WORLD))(prompt, drawn, shown);
}

static void on_make(void* scene, uint64_t part, uint8_t* prompt, uint8_t* drawn) {
	if (take(prompt, NULL, 1, IN_WORLD, 1)) return;
	((void (*)(void*, uint64_t, void*, void*))(base + MAKE_IN_WORLD))(scene, part, prompt, drawn);
}

static void on_list(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* prompt) {
	if (take(prompt, drawn, shown, IN_LIST, 0)) return;
	((void (*)(void*, uint8_t, void*, uint8_t))(base + DRAW_IN_LIST))(screen, shown, drawn, remove);
}

static int read_command(uint16_t number, uint8_t* about) {
	HANDLE self = GetCurrentProcess();
	uint8_t* table;
	if (!number || !read_at(self, base + COMMANDS, &table, 8) || !table) return 0;
	return read_at(self, table + (size_t)number * COMMAND_SIZE, about, COMMAND_SIZE);
}

static void strip_words(const char* all, int length, char* into) {
	int count = 0, i = 0;
	while (i < length && all[i] && count <= MOST_WORDS) {
		const char* end = all[i] == '~' ? strchr(all + i + 1, '~') : NULL;
		if (end) { i = (int)(end - all) + 1; continue; }
		char letter = (uint8_t)all[i] < ' ' || all[i] == '|' ? ' ' : all[i];
		i++;
		if (letter != ' ' || (count && into[count - 1] != ' ')) into[count++] = letter;
	}
	if (count > MOST_WORDS) for (count = MOST_WORDS; count && ((uint8_t)into[count] & 0xC0) == 0x80; count--);
	while (count && into[count - 1] == ' ') count--;
	into[count] = 0;
}

static void read_words(const uint8_t* from, char* into) {
	char all[MOST_READ + 1];
	const uint8_t* at = NULL;
	int is_inside = from[WORDS_SIZE - 1] & 0x80;
	int length = is_inside ? from[WORDS_SIZE - 1] & 0x7f : *(uint16_t*)(from + 8);
	into[0] = 0;
	if (length > MOST_READ) length = MOST_READ;
	if (is_inside) memcpy(all, from, length = length > WORDS_SIZE - 1 ? WORDS_SIZE - 1 : length);
	else {
		memcpy(&at, from, sizeof at);
		if (!at || !length || !read_at(GetCurrentProcess(), at, all, length)) return;
	}
	all[length] = 0;
	strip_words(all, length, into);
}

static float size_of(const float* two) { return sqrtf(two[0] * two[0] + two[1] * two[1]); }

static void add_move(float x, float y) {
	AcquireSRWLockExclusive(&moving);
	owed[0] += x;
	owed[1] += y;
	mouse_total += fabsf(x) + fabsf(y);
	float far_by = size_of(owed), most = STICK_SPEED * STICK_OWED;
	if (far_by > most) for (int i = 0; i < 2; i++) owed[i] *= most / far_by;
	ReleaseSRWLockExclusive(&moving);
}

static void take_stick(LONGLONG now, LONGLONG second) {
	float seconds = (float)(now - stick_at) / (float)second;
	if (stick_at && seconds < 0.003f) return;
	if (!stick_at || seconds > 0.1f) seconds = 0.1f;
	stick_at = now;
	float far_by = size_of(owed), most = STICK_SPEED * seconds;
	stick[0] = stick[1] = 0;
	if (far_by < 0.01f) return;
	float given = far_by < most ? far_by : most;
	float push = STICK_DEAD + (1 - STICK_DEAD) * given / most;
	for (int i = 0; i < 2; i++) {
		stick[i] = owed[i] / far_by * push;
		owed[i] -= owed[i] / far_by * given;
	}
	if (push > stick_most) stick_most = push;
}

static void on_view(void* pad, float x, float y) {
	if (is_close) {
		LARGE_INTEGER now, second;
		QueryPerformanceCounter(&now);
		QueryPerformanceFrequency(&second);
		float own[2] = { x, y };
		AcquireSRWLockExclusive(&moving);
		take_stick(now.QuadPart, second.QuadPart);
		if (size_of(stick) > size_of(own)) { x = stick[0]; y = stick[1]; }
		ReleaseSRWLockExclusive(&moving);
	}
	((void (*)(void*, float, float))(base + TURN_VIEW))(pad, x, y);
}

static LRESULT CALLBACK on_mouse(int code, WPARAM what, LPARAM with) {
	const MSLLHOOKSTRUCT* move = (const MSLLHOOKSTRUCT*)with;
	POINT from;
	DWORD owner = 0;
	if (code == HC_ACTION && what == WM_MOUSEMOVE && is_close && !(move->flags & LLMHF_INJECTED)) {
		GetWindowThreadProcessId(GetForegroundWindow(), &owner);
		if (owner == GetCurrentProcessId() && GetCursorPos(&from)) add_move((float)(move->pt.x - from.x), (float)(move->pt.y - from.y));
	}
	return CallNextHookEx(NULL, code, what, with);
}

static DWORD WINAPI hear_mouse(void* with) {
	(void)with;
	HMODULE self = NULL;
	SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
	SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
	GetModuleHandleExW(6, (LPCWSTR)on_mouse, &self);
	HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, on_mouse, self, 0);
	MSG message;
	while (hook && is_close) {
		MsgWaitForMultipleObjects(0, NULL, FALSE, 50, QS_ALLINPUT);
		while (PeekMessageW(&message, NULL, 0, 0, PM_REMOVE));
	}
	if (hook) UnhookWindowsHookEx(hook);
	InterlockedExchange(&is_heard, 0);
	return 0;
}

static void look_close(int close) {
	if (close && !is_close) {
		AcquireSRWLockExclusive(&moving);
		owed[0] = owed[1] = stick[0] = stick[1] = mouse_total = stick_most = 0;
		stick_at = 0;
		ReleaseSRWLockExclusive(&moving);
	}
	if (!close && is_close && lines < MOST_LINES) {
		char text[96];
		snprintf(text, sizeof text, "looked from close by: the mouse moved %ld points, the stick up to %ld%%", whole(mouse_total), whole(stick_most * 100));
		say(text);
		lines++;
	}
	InterlockedExchange(&is_close, close);
	if (!close || InterlockedCompareExchange(&is_heard, 1, 0)) return;
	HANDLE thread = CreateThread(NULL, 0, hear_mouse, NULL, 0, NULL);
	if (thread) CloseHandle(thread);
	else InterlockedExchange(&is_heard, 0);
}

static uint8_t* stands_for(uint8_t* focus) { return *(uint8_t**)(focus + FOCUS_PROMPT); }

static void on_focus_list(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* focus) {

	if (!stands_for(focus) && is_on) return;
	if (stands_for(focus) && take(stands_for(focus), drawn, shown, IN_FOCUS, 0)) return;
	((void (*)(void*, uint8_t, void*, uint8_t))(base + DRAW_IN_LIST))(screen, shown, drawn, remove);
}

static void on_focus_world(uint8_t* focus, uint8_t* drawn) {
	if (take(stands_for(focus), drawn, 1, IN_FOCUS, 1)) return;
	((void (*)(void*, void*))(base + DRAW_FOCUS_WORLD))(focus, drawn);
}

static void on_focus_make(void* scene, uint64_t part, uint8_t* focus) {
	if (take(stands_for(focus), NULL, 1, IN_FOCUS, 1)) return;
	((void (*)(void*, uint64_t, void*))(base + MAKE_FOCUS_WORLD))(scene, part, focus);
}

static char button_of(uint16_t number) {
	uint8_t about[COMMAND_SIZE];
	uint32_t button = read_command(number, about) ? *(uint32_t*)(about + COMMAND_BUTTON) - 0x3000 : 16;
	return button < 16 ? (char)('a' + button) : 0;
}

static char two_ways(const uint8_t* prompt) {
	int count = *(const int*)(prompt + PROMPT_COMMANDS), found = 0;
	if (count < 2 || count > 4) return 0;
	for (int i = 0; i < count; i++) {
		char button = button_of(*(const uint16_t*)(prompt + PROMPT_COMMAND + 4 * i));
		if (button < 'a' || button > 'd') return 0;
		found |= 1 << (button - 'a');
	}
	return found == 5 ? 'q' : found == 10 ? 'r' : 0;
}

static uint16_t command_of(const uint8_t* prompt) { return *(const uint16_t*)(prompt + PROMPT_COMMAND); }

static float* find_command(uint16_t number, int* on, uint8_t** flags) {
	uint8_t about[COMMAND_SIZE], *values;
	float now[4];
	if (!read_command(number, about) || !(about[COMMAND_FLAGS] & 2)) return NULL;
	memcpy(&values, about + COMMAND_VALUES, 8);
	if (!values || !read_at(GetCurrentProcess(), values, now, sizeof now)) return NULL;
	*flags = *(uint8_t**)(base + COMMANDS) + (size_t)number * COMMAND_SIZE + COMMAND_FLAGS;
	*on = about[COMMAND_ON] == 1 && about[COMMAND_ON + 1] != 1;
	return (float*)values;
}

static uint32_t press_as_ours(uint8_t* what, void* moment, uint8_t* prompt, int down, int was_down) {
	int on = 0;
	uint8_t* flags = NULL;
	float* values = find_command(command_of(prompt), &on, &flags);
	uint32_t result;
	AcquireSRWLockExclusive(&pressing);
	if (values) {
		float now = values[1], before = values[3];
		uint8_t bit = *flags & 1;
		values[1] = (float)down;
		values[3] = (float)was_down;
		*flags = (uint8_t)((*flags & ~1) | (down ? 1 : 0));
		result = ((uint32_t (*)(void*, void*))(base + RUN_PRESS))(what, moment);
		values[1] = now;
		values[3] = before;
		*flags = (uint8_t)((*flags & ~1) | bit);
	}
	else result = ((uint32_t (*)(void*, void*))(base + RUN_PRESS))(what, moment);
	ReleaseSRWLockExclusive(&pressing);
	if (down != was_down) {
		AcquireSRWLockExclusive(&lock);
		snprintf(news, sizeof news, "%08x  our button is %s, the game says %u%s", *(uint32_t*)(prompt + PROMPT_CODE), down ? "down" : "up", result, !values ? ", its command was not found" : on ? "" : ", and does not listen to its command");
		ReleaseSRWLockExclusive(&lock);
	}
	return result;
}

static uint32_t press(uint8_t* what, void* moment, uint8_t* prompt, int is_tap) {
	uint32_t code = *(uint32_t*)(prompt + PROMPT_CODE);
	int ours = 0, done = 0, down = 0, was_down = 0, still = 0, on, kind = press_kind(prompt);
	uint8_t* flags;
	if (two_ways(prompt)) kind = 2;
	AcquireSRWLockExclusive(&lock);
	Prompt* one = find_prompt(prompt);
	ours = is_ours && one && one->code == code && is_taken(one) && kind != 2 && (one->is_told || one->was_down[is_tap]);
	if (ours) {
		Held* by = NULL;
		for (int i = 0; i < MOST_HELD && !by; i++) {
			if (held[i].on && GetTickCount64() > held[i].until) held[i].on = 0;
			if (held[i].on && held[i].code == code && is_meant(one, &held[i])) by = &held[i];
		}

		down = by && ((prompt[PROMPT_FLAGS] & 1) || one->was_down[is_tap]);
		was_down = one->was_down[is_tap] || (down && by->was[is_tap]);
		one->was_down[is_tap] = down;

		still = one->still[is_tap] > 0;
		one->still[is_tap] = down ? STILL : still ? one->still[is_tap] - 1 : 0;
		if (down) {
			by->was[is_tap] = 1;
			if (!by->prompt) by->prompt = prompt;
		}
	}
	if (ours && (kind == 3 || ((down || was_down || still) && find_command(command_of(prompt), &on, &flags)))) {
		ReleaseSRWLockExclusive(&lock);
		return press_as_ours(what, moment, prompt, down, was_down);
	}
	if (down && !was_down && !(is_tap && *(void**)(prompt + PROMPT_HOLD))) {
		done = 1;
		done_code = code;
		has_done = 1;
	}
	ReleaseSRWLockExclusive(&lock);
	if (!ours) return ((uint32_t (*)(void*, void*))(base + RUN_PRESS))(what, moment);
	what[PRESS_DONE] = (uint8_t)done;
	float* full = (float*)(what + PRESS_PROGRESS);
	if (*full > 0) *full = 0;
	return done ? DONE : 0;
}

static uint32_t on_tap(uint8_t* what, void* moment, uint64_t unused, uint64_t unused_2, uint8_t* prompt) {
	(void)unused; (void)unused_2;
	return press(what, moment, prompt, 1);
}

static uint32_t on_hold(uint8_t* what, void* moment, uint64_t unused, uint64_t unused_2, uint8_t* prompt) {
	(void)unused; (void)unused_2;
	return press(what, moment, prompt, 0);
}

static void on_end(void* slot, void* screen, uint32_t frame, uint32_t part) {
	((void (*)(void*, void*, uint32_t, uint32_t))(base + DRAW_FOCUS))(slot, screen, frame, part);
	AcquireSRWLockExclusive(&lock);
	for (int i = 0; i < MOST_PROMPTS; i++) {
		prompts[i].shown = prompts[i].drawn;
		prompts[i].drawn = 0;
	}
	ReleaseSRWLockExclusive(&lock);
}

typedef struct { char words[MOST_WORDS + 2]; uint16_t command; char button; uint32_t odd; } Row;
static Row rows[MOST_ROWS], next_rows[MOST_ROWS];
static int rows_count, next_count, is_map, rows_changed;

static int is_of_map(uint32_t name) {
	for (int i = 0; i < sizeof MAP_COMMANDS / sizeof *MAP_COMMANDS; i++) if (MAP_COMMANDS[i] == name) return 1;
	return 0;
}

static void on_buttons(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* from) {
	uint8_t about[ROW_SIZE], command[COMMAND_SIZE];
	int ours = 0;
	if (read_at(GetCurrentProcess(), from, about, sizeof about)) {
		uint16_t number = *(uint16_t*)(about + ROW_COMMAND);
		int is_known = read_command(number, command);
		uint32_t button = is_known ? *(uint32_t*)(command + COMMAND_BUTTON) - 0x3000 : 16;
		AcquireSRWLockExclusive(&lock);
		is_map |= is_known && is_of_map(*(uint32_t*)(command + COMMAND_NAME));
		ours = !is_map && is_on;
		if (ours && shown && next_count < MOST_ROWS) {
			Row* one = &next_rows[next_count++];
			memset(one, 0, sizeof *one);
			about[ROW_ICON] = 0;
			strip_words((char*)about + ROW_WORDS, (int)strlen((char*)about + ROW_WORDS), one->words);
			one->command = number;
			one->button = button < 16 ? (char)('a' + button) : 0;
			one->odd = *(uint32_t*)(about + ROW_ODD);
		}
		ReleaseSRWLockExclusive(&lock);
	}
	if (!ours) ((void (*)(void*, uint8_t, void*, uint8_t))(base + DRAW_IN_LIST))(screen, shown, drawn, remove);
}

static void on_rows_end(void* screen) {
	((void (*)(void*))(base + END_ROWS))(screen);
	AcquireSRWLockExclusive(&lock);
	rows_changed |= rows_count != next_count || memcmp(rows, next_rows, next_count * sizeof *rows);
	memcpy(rows, next_rows, sizeof rows);
	rows_count = next_count;
	next_count = is_map = 0;
	ReleaseSRWLockExclusive(&lock);
}

static int is_part(uint8_t* part, uint32_t kind) {
	uint8_t** type = *(uint8_t***)part;
	return ((uint8_t (*)(void*, const uint32_t*))type[3])(part, &kind);
}

static uint8_t* part_around(const uint8_t* part) { return *(uint8_t* const*)(part + PART_PARENT); }

static void set_alpha(uint8_t* part, uint8_t alpha) { ((void (*)(void*, uint8_t))(base + SET_ALPHA))(part, alpha); }

static void clear_menu(uint8_t* part) {
	uint8_t* had = InterlockedExchangePointer((void* volatile*)&menu_panel, NULL);
	int is_in_list = 0, is_in_scroller = 0;
	for (int i = 0; part && i < 10; i++) {
		uint8_t* around = part_around(part);
		if (is_in_scroller && around && is_part(around, A_CANVAS)) {
			if (!is_part(part, A_PANEL)) return;
			if (had != part || part[PART_ALPHA]) menu_alpha = part[PART_ALPHA];
			if (!menu_alpha) return;
			set_alpha(part, 0);
			menu_type = *(uint8_t**)part;
			InterlockedExchangePointer((void* volatile*)&menu_panel, part);
			return;
		}
		if (is_in_list && is_part(part, A_SCROLLER)) is_in_scroller = 1;
		if (is_part(part, A_STACK)) is_in_list = 1;
		part = around;
	}
}

static void give_menu_back(void) {
	uint8_t about[PART_ALPHA + 1];
	uint8_t* panel = InterlockedExchangePointer((void* volatile*)&menu_panel, NULL);
	if (panel && read_at(GetCurrentProcess(), panel, about, sizeof about) && *(uint8_t**)about == menu_type && !about[PART_ALPHA]) set_alpha(panel, menu_alpha);
}

static int is_menu_ours(void) { return menu_label && is_on && !is_gone; }

static uint32_t* on_fade(uint8_t* fade, uint32_t* which) {
	if (fade[FADE_IS_IN]) {
		uint8_t* list = *(uint8_t**)(*(uint8_t**)(fade + 0x30) + 0x10);
		if (is_menu_ours()) clear_menu(list);
		else give_menu_back();
	}
	return ((uint32_t* (*)(void*, uint32_t*))(base + FADE))(fade, which);
}

static void on_faded(uint8_t* fade, uint8_t** what) {
	uint32_t kind = 0;
	((void (*)(void*, uint32_t*))((*(uint8_t***)what)[1]))(what, &kind);
	((void (*)(void*, void*))(base + FADED))(fade, what);
	if (kind == FADE_IS_OVER && !fade[FADE_IS_IN]) give_menu_back();
}

static uint32_t on_menu(uint8_t* says, uint64_t unused, uint8_t* row, uint32_t how) {
	if (*(uint32_t*)(says + SAY_TO) == SAY_MENU && row) {
		LONG number = (LONG)((uint32_t (*)(void*))(base + ROW_NUMBER))(row) - MENU_EMPTY;
		if ((how & 3) == 3) {

			if (!menu_panel && is_menu_ours()) clear_menu(row);
			InterlockedExchange(&menu_focus, number);
		}
		else if (!(how & 1) && (how & 0x308)) InterlockedExchange(&menu_done, number);
	}
	return ((uint32_t (*)(void*, uint64_t, void*, uint32_t))(base + SAY_WHAT))(says, unused, row, how);
}

static void on_old_list(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* unused) {
	(void)unused;
	uint64_t id = *(uint64_t*)(drawn + DRAWN_ID);
	AcquireSRWLockExclusive(&lock);
	int ours = 0;
	for (int i = 0; i < MOST_PROMPTS && !ours; i++) ours = prompts[i].prompt && prompts[i].id == id && id && is_taken(&prompts[i]);
	ReleaseSRWLockExclusive(&lock);
	if (ours && is_on) return;
	((void (*)(void*, uint8_t, void*, uint8_t))(base + DRAW_IN_LIST))(screen, shown, drawn, remove);
}

static uint8_t* find_words(uint32_t i) {
	uint64_t handle = 0xFFFFFFFF00000000ull;
	uint8_t* object = ((uint8_t* (*)(uint64_t*, uint32_t, uint8_t, void*))(base + FIND_TEXT))(&handle, FIRST_LABEL + i, 1, NULL);
	uint8_t* words;
	return object && read_at(GetCurrentProcess(), object + 8, &words, 8) ? words : NULL;
}

static int is_new_label(const char* text, const char* mark, size_t length, const char* had, const uint8_t* words) {
	return memcmp(text, mark, length) == 0 && (!had || (text[length] == '.' && (const char*)words != had));
}

static size_t room_of(const uint8_t* words) {
	size_t room = 0;
	char letter;
	while (room < 300 && read_at(GetCurrentProcess(), words + room, &letter, 1) && letter) room++;
	return room < 100 || room == 300 ? 0 : room;
}

#define MOST_HIDDEN 24
typedef struct { uint32_t around, name; char how; } Hidden;
static Hidden hidden[MOST_HIDDEN];
static int hidden_count;

#define MOST_TOUCHED 128
static struct { uint8_t* part; void* type; Hidden as; } touched[MOST_TOUCHED];
static int touched_count, next_touched;
static SRWLOCK hidden_lock = SRWLOCK_INIT;

static int is_hidden(const Hidden* one) {
	for (int i = 0; i < hidden_count; i++) if (hidden[i].around == one->around && hidden[i].name == one->name && hidden[i].how == one->how) return 1;
	return 0;
}

static void touch(uint8_t* part, const Hidden* as) {
	int i = 0;
	while (i < touched_count && touched[i].part != part) i++;
	if (i == MOST_TOUCHED) i = next_touched++ % MOST_TOUCHED;
	touched[i].part = part;
	touched[i].type = *(void**)part;
	touched[i].as = *as;
	if (i == touched_count) touched_count++;
}

static void give_back(void) {
	uint8_t about[PART_ALPHA + 1], *clear[MOST_TOUCHED];
	int count = 0, all = 0, clear_count = 0;
	AcquireSRWLockExclusive(&hidden_lock);
	for (int i = 0; i < touched_count;) {
		if (is_hidden(&touched[i].as)) { i++; continue; }
		uint8_t* part = touched[i].part;
		if (read_at(GetCurrentProcess(), part, about, sizeof about) && *(void**)about == touched[i].type && *(uint32_t*)(about + PART_NAME) == touched[i].as.name) {
			if (touched[i].as.how != '~') part[PART_WANTED] = 1;
			else if (!about[PART_ALPHA]) clear[clear_count++] = part;
			count++;
		}
		all++;
		touched[i] = touched[--touched_count];
	}
	ReleaseSRWLockExclusive(&hidden_lock);
	for (int i = 0; i < clear_count; i++) set_alpha(clear[i], 100);
	if (!all) return;
	char text[96];
	snprintf(text, sizeof text, "no longer hidden: %d parts of the screen given back, %d gone", count, all - count);
	say(text);
}

static void hear_hidden(const char* from) {
	uint32_t around = 0, name;
	int count = 0;
	AcquireSRWLockExclusive(&hidden_lock);
	for (from = strpbrk(from, "|"); from && count < MOST_HIDDEN; from = strpbrk(from + 1, "|:,")) {
		if (*from == '|') { if (sscanf(from + 1, "%8x", &around) != 1) break; }
		else {
			char how = from[1] == '-' || from[1] == '~' ? from[1] : 0;
			from += how != 0;
			if (sscanf(from + 1, "%8x", &name) != 1) continue;
			hidden[count].around = around;
			hidden[count].how = how;
			hidden[count++].name = name;
		}
	}
	hidden_count = count;
	ReleaseSRWLockExclusive(&hidden_lock);
}

static void on_show(uint8_t* part) {
	const uint8_t* around = part_around(part);
	uint32_t name = *(uint32_t*)(part + PART_NAME);
	int is_off = 0;
	char how = 0;
	if (around && hidden_count) {
		uint32_t of = *(uint32_t*)(around + PART_NAME), many = *(uint32_t*)(around + PART_COUNT);
		uint8_t** parts = *(uint8_t***)(around + PART_PARTS);
		AcquireSRWLockExclusive(&hidden_lock);
		for (int i = 0; i < hidden_count; i++) {
			if (hidden[i].around != of) continue;
			if (hidden[i].name == name) { is_off = 1; how = hidden[i].how; if (how != '-') touch(part, &hidden[i]); }

			else if (!hidden[i].how) for (uint32_t j = 0; parts && j < many; j++) {
				if (parts[j] && !parts[j][PART_WANTED] && *(uint32_t*)(parts[j] + PART_NAME) == hidden[i].name) touch(parts[j], &hidden[i]);
			}
		}
		ReleaseSRWLockExclusive(&hidden_lock);
	}
	if (is_off && how != '~') {
		if (!how) part[PART_WANTED] = 0;
		return;
	}
	((void (*)(void*))(base + SHOW_PART))(part);
	if (is_off) set_alpha(part, 0);
}

static int on_tab(int count, void* tabs, uint8_t* tab) {
	int place = ((int (*)(int, void*, uint8_t*))(base + FIND_TAB))(count, tabs, tab);
	const uint8_t* around = part_around(tab);
	uint8_t* bar = *(uint8_t**)(tab + TAB_BAR);
	int hides_here = 0;
	if (!around || !bar) return place;
	AcquireSRWLockShared(&hidden_lock);
	for (int i = 0; i < hidden_count; i++) hides_here |= hidden[i].around == *(uint32_t*)(around + PART_NAME);
	ReleaseSRWLockShared(&hidden_lock);
	if (hides_here && place > 0 && *(int*)(bar + BAR_FIRST) == place && *(int*)(bar + BAR_NOW) == -1) *(int*)(bar + BAR_NOW) = 0;
	return place;
}

static void find_labels(void) {
	char text[sizeof MORE_MARK];
	const char* had = label;
	const char* had_more = more_label;
	const char* had_mods = mods_label;
	const char* had_menu = menu_label;
	HANDLE self = GetCurrentProcess();
	void* key = base + TEXT_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	int is_new = 0;
	uint32_t asks = 0, hides = 0;
	for (uint32_t i = 0; i < LABELS; i++) {
		uint8_t* words = find_words(i);
		if (!words || !read_at(self, words, text, sizeof text)) continue;
		if (memcmp(text, PRESS_MARK, sizeof PRESS_MARK - 1) == 0) asks = i + 1;
		if (memcmp(text, HIDE_MARK, sizeof HIDE_MARK - 1) == 0) hides = i + 1;
		int is_ours_too = is_new_label(text, MODS_MARK, sizeof MODS_MARK - 1, had_mods, words);
		int is_more = is_new_label(text, MORE_MARK, sizeof MORE_MARK - 1, had_more, words);
		int is_menu = is_new_label(text, MENU_MARK, sizeof MENU_MARK - 1, had_menu, words);
		if (!is_ours_too && !is_more && !is_menu && !is_new_label(text, MARK, sizeof MARK - 1, had, words)) continue;
		size_t room = room_of(words);
		if (!room) continue;
		if (is_ours_too) { mods_room = room; mods_label = (char*)words; continue; }
		if (is_menu) { menu_room = room; menu_label = (char*)words; continue; }
		if (is_more) { more_room = room; more_label = (char*)words; continue; }
		label_room = room;
		label = (char*)words;
		is_new = 1;
	}
	char list[256] = { 0 };
	uint8_t* from = hides ? find_words(hides - 1) : NULL;
	for (size_t i = 0; from && i < sizeof list - 1 && read_at(self, from + i, list + i, 1) && list[i]; i++);
	((void (*)(void*))(base + UNLOCK))(key);
	hear_hidden(is_away() ? "" : list);
	give_back();
	if (asks != press_label) { press_label = asks; press_heard = 0; }
	if (is_new) say("the resource's label was found: telling it what the game shows");
}

static void hear_held(const char* from) {
	int said[MOST_HELD] = { 0 };
	for (; from; from = strchr(from, ';') ? strchr(from, ';') + 1 : NULL) {
		uint32_t code;
		long at[3] = { 0 };
		int got = sscanf(from, "%8x,%ld,%ld,%ld", &code, &at[0], &at[1], &at[2]);
		if (got != 1 && got != 4) continue;
		int one = -1;
		for (int i = 0; i < MOST_HELD && one < 0; i++) if (held[i].on && held[i].code == code && !memcmp(held[i].place, at, sizeof at)) one = i;
		for (int i = 0; i < MOST_HELD && one < 0; i++) if (!held[i].on) { memset(&held[i], 0, sizeof held[i]); one = i; }
		if (one < 0) continue;
		uint8_t* prompt = find_told(code, at);
		held[one].on = said[one] = 1;
		held[one].code = code;
		memcpy(held[one].place, at, sizeof at);
		for (int i = 0; i < 3; i++) held[one].at[i] = at[i] / 1000.0f;
		held[one].until = GetTickCount64() + DOWN_FOR;
		if (prompt) held[one].prompt = prompt;
	}
	for (int i = 0; i < MOST_HELD; i++) if (!said[i]) held[i].on = 0;
}

static void hear(void) {
	char text[256] = { 0 };
	if (!press_label) return;
	void* key = base + TEXT_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	uint8_t* words = find_words(press_label - 1);
	for (size_t i = 0; words && i < sizeof text - 1 && read_at(GetCurrentProcess(), words + i, text + i, 1) && text[i]; i++);
	((void (*)(void*))(base + UNLOCK))(key);
	uint32_t number, ours, code;
	int got = sscanf(text, PRESS_MARK "%6u|%1u|", &number, &ours);
	if (got < 2) number = press_number, ours = 0;
	InterlockedExchange(&is_gone, got == 2 && strstr(text, GONE_MARK) != NULL);
	if (is_gone) quiet = QUIET_FOR;
	else if (got == 2 && number != last_number) quiet = 0;
	if (got == 2) last_number = number;
	if (is_away()) ours = 0;
	int changed, done;
	AcquireSRWLockExclusive(&lock);
	changed = (ours != 0) != is_ours;
	is_ours = ours != 0;
	if (ours != 2) for (int i = 0; i < MOST_HELD; i++) held[i].on = 0;
	else if (press_heard && number != press_number) hear_held(strchr(strchr(text, '|') + 1, '|') + 1);
	press_number = number;
	press_heard = 1;
	done = has_done;
	code = done_code;
	has_done = 0;
	char heard[sizeof news];
	strcpy(heard, news);
	news[0] = 0;
	ReleaseSRWLockExclusive(&lock);
	if (heard[0] && lines < MOST_LINES) { say(heard); lines++; }
	if (changed) next_look = 0;
	if (changed) say(ours ? "buttons are the resource's now" : "buttons are the game's again");
	if (done && lines < MOST_LINES) {
		snprintf(text, sizeof text, "%08x  done by the resource's press", code);
		say(text);
		lines++;
	}
}

static int is_pool(uint8_t* about) {
	uint8_t* pool;
	HANDLE self = GetCurrentProcess();
	return read_at(self, base + BLIPS, &pool, 8) && pool && read_at(self, pool, about, 0x38) && *(uint8_t**)about && *(uint8_t**)(about + 0x28)
		&& *(uint32_t*)(about + 8) == BLIP_SIZE && *(uint32_t*)(about + 0xC) < 0x10000;
}

static int read_reach(uint32_t change, float* reach) {
	HANDLE self = GetCurrentProcess();
	uint8_t* all;
	uint16_t many;
	for (int deep = 0; change && deep < 8; deep++) {
		if (!read_at(self, base + CHANGES, &all, 8) || !all || !read_at(self, base + CHANGES + 8, &many, 2)) return 0;
		uint8_t* found = ((uint8_t* (*)(void*, uint16_t, uint32_t))(base + FIND_CHANGE))(all, many, change);
		uint8_t about[0x18], part[0x40], *parts[32];
		if (!found || !read_at(self, found, about, sizeof about)) return 0;
		uint32_t count = *(uint32_t*)(about + 0xC);
		if (count > 32 || !read_at(self, *(uint8_t**)(about + 0x10), parts, count * sizeof *parts)) return 0;
		for (uint32_t i = count; i-- > 0;) {
			if (!read_at(self, parts[i], part, sizeof part) || *(uint8_t**)part != base + REACH_KIND) continue;
			float always = *(float*)(part + 0x10), curve[7];
			if (always >= 0) { *reach = always > 0 ? 1e30f : -1; return 1; }
			uint8_t* from = *(uint8_t**)(part + 0x38) ? *(uint8_t**)(part + 0x38) : *(uint8_t**)(part + 8);
			if (!from || !read_at(self, from, curve, sizeof curve)) continue;

			float middle = (sqrtf(curve[5]) + sqrtf(curve[6])) / 2;
			*reach = curve[1] > 0 ? middle * middle : -1;
			return 1;
		}
		change = *(uint32_t*)about;
	}
	return 0;
}

static void change_blip(uint8_t* blip, uint32_t how) { ((void (*)(void*, uint32_t))(base + how))(blip, NEVER_SEEN); }

static void look_at_lens(uint8_t* blip, int hide) {
	uint32_t name = *(uint32_t*)(blip + BLIP_NAME), changes[16], count = *(uint32_t*)(blip + BLIP_CHANGES), sum = 0;
	ULONGLONG now = GetTickCount64();
	Lens* one = NULL;
	for (int i = 0; i < MOST_LENSES && !one; i++) if (lenses[i].name == name) one = &lenses[i];
	if (!one && !hide) return;
	for (int i = 0; i < MOST_LENSES && !one; i++) if (!lenses[i].name) one = &lenses[i];
	if (!one || count > 16 || !read_at(GetCurrentProcess(), *(uint8_t**)(blip + BLIP_CHANGES + 4), changes, count * sizeof *changes)) return;
	if (!one->name) { memset(one, 0, sizeof *one); one->name = name; }
	one->is_there = 1;
	int at = -1;
	for (uint32_t i = 0; i < count; i++) {
		if (changes[i] == NEVER_SEEN) at = (int)i;
		else sum = sum * 31 + changes[i];
	}
	if (!hide) {
		if (one->is_ours) change_blip(blip, DROP_CHANGE);
		one->is_ours = 0;
		return;
	}
	memcpy(one->at, blip + BLIP_AT, sizeof one->at);
	one->far_by = *(float*)(blip + BLIP_FAR_BY);
	if (at >= 0 && !one->is_ours) { one->frames = 0; return; }
	if (one->frames < 100) one->frames++;
	if (one->frames == 1 || sum != one->changes) {
		one->changes = sum;
		one->reach = -1;
		for (uint32_t i = count; i-- > 0;) if (changes[i] != NEVER_SEEN && read_reach(changes[i], &one->reach)) break;
	}

	if (at == (int)count - 1 && count || now - one->asked < LENS_AGAIN) return;
	if (at >= 0) change_blip(blip, DROP_CHANGE);
	change_blip(blip, ADD_CHANGE);
	one->is_ours = 1;
	one->asked = now;
}

static void look_at_lenses(int hide) {
	uint8_t about[0x38];
	for (int i = 0; i < MOST_LENSES; i++) lenses[i].is_there = lenses[i].is_beside = 0;
	if (is_pool(about)) {
		uint8_t* first = *(uint8_t**)about;
		const uint32_t* flags = *(uint32_t**)(about + 0x28);
		uint32_t count = *(uint32_t*)(about + 0xC), mask = *(uint32_t*)(about + 0x30);
		for (uint32_t i = 0; i < count; i++) {
			uint8_t* blip = first + (size_t)i * BLIP_SIZE;
			if ((flags[i] & mask) == mask && *(uint32_t*)(blip + BLIP_PICTURE) == LENS_PICTURE && !blip[BLIP_GOING]) look_at_lens(blip, hide);
		}
	}
	for (int i = 0; i < MOST_LENSES; i++) if (!lenses[i].is_there) lenses[i].name = 0;
}

static Lens* find_lens(uint32_t name, const float* at) {
	Lens* found = NULL;
	float least = LENS_NEAR * LENS_NEAR;
	for (int i = 0; i < MOST_LENSES; i++) {
		Lens* one = &lenses[i];
		if (!one->name) continue;
		if (one->name == name) return one;
		float by = 0;
		for (int k = 0; k < 3; k++) by += (one->at[k] - at[k]) * (one->at[k] - at[k]);
		if (by < least) { least = by; found = one; }
	}
	return found;
}

static int pick_far(Lens** into) {
	int count = 0;
	for (int i = 0; i < MOST_LENSES; i++) {
		Lens* one = &lenses[i];
		if (!one->name || !one->is_ours || one->is_beside || one->frames < 3 || one->far_by > one->reach) continue;
		int at = count < MOST_FAR ? count++ : MOST_FAR;
		for (; at > 0 && into[at - 1]->far_by > one->far_by; at--) if (at < MOST_FAR) into[at] = into[at - 1];
		if (at < MOST_FAR) into[at] = one;
	}
	return count;
}

static int look_at(Prompt* one, int* usable, float* alpha, char* words) {
	static uint8_t about[PROMPT_SIZE];
	HANDLE self = GetCurrentProcess();
	if (!read_at(self, one->prompt, about, sizeof about)) return 0;
	if (*(uint32_t*)(about + PROMPT_CODE) != one->code || *(int*)(about + PROMPT_KEPT_OFF)) return 0;

	if (!(about[PROMPT_STATE] & 1) && one->where != IN_FOCUS) return 0;

	__declspec(align(32)) uint8_t attached[ATTACHED_SIZE + 0x20] = { 0 };
	__declspec(align(16)) float at[4] = { 0 };
	memcpy(attached, about + PROMPT_ATTACHED, ATTACHED_SIZE);
	int in_corner = one->in_list || (one->code == PHONE && !(about[PROMPT_HOW] & 0x7f));
	if (!in_corner && !((uint8_t (*)(void*, float*))(base + FIND_POINT))(attached, at)) return 0;
	int kind = 0;
	uint32_t ms = 0;
	uint8_t* hold = *(uint8_t**)(about + PROMPT_HOLD);
	if (!hold && *(uint32_t*)(about + PROMPT_WAY) == 2) {
		if (!in_corner) return 0;
		kind = 2;
	}
	if (hold) {
		uint8_t press[HOLD_SIZE];
		if (!read_at(self, hold, press, sizeof press)) return 0;
		uint8_t* type = *(uint8_t**)press;
		kind = type == base + HOLD_KIND || type == base + HOLD_KIND_2 ? 1 : type == base + WHILE_KIND ? 3 : 2;
		if (kind == 2 && !in_corner) return 0;
		int on;
		uint8_t* flags;
		if (kind == 3 && !find_command(command_of(about), &on, &flags)) kind = 2;
		if (kind == 1) ms = *(uint32_t*)(press + HOLD_MS);
	}
	memcpy(one->at, at, sizeof one->at);
	char both = two_ways(about);
	if (both && in_corner) kind = 2;
	one->button = both ? both : button_of(command_of(about));
	one->kind = kind;
	one->ms = ms > 60000 ? 0 : ms;
	one->has_place = 1;
	one->in_corner = in_corner;
	read_words(about + PROMPT_WORDS, words);
	Lens* lens = in_corner || !*(uint32_t*)(about + PROMPT_ICON) ? NULL : find_lens(one->blip, at);
	if (lens) {
		char own[MOST_WORDS + 2];
		strcpy(own, words);
		snprintf(words, MOST_WORDS + 6, own[0] ? "#1 %s" : "#1", own);
		lens->is_beside = 1;
	}
	*usable = about[PROMPT_FLAGS] & 1;
	*alpha = *(float*)(about + PROMPT_ALPHA);
	return 1;
}

static size_t describe(Prompt* one, char* into, size_t room) {
	char words[MOST_WORDS + 6] = { 0 };
	int usable = 1;
	float alpha = 1;
	if (!look_at(one, &usable, &alpha, words) && !(one->full && one->has_place)) return 0;
	char place[40] = "-";
	if (!one->in_corner) snprintf(place, sizeof place, "%ld,%ld,%ld", whole(1000 * one->at[0]), whole(1000 * one->at[1]), whole(1000 * one->at[2]));
	int wrote = snprintf(into, room, "|%08x,%s,%d%.1s,%u,%ld,%d,%ld%s%s", one->code, place, one->kind, one->button ? &one->button : "", one->ms, one->full ? 1000 : whole(one->progress * 1000), usable, whole(alpha * 100), words[0] ? "," : "", words);
	return wrote > 0 && (size_t)wrote < room ? (size_t)wrote : 0;
}

typedef struct { char text[300]; size_t used, room; } Page;

static int add_entry(Page* pages, const char* entry, size_t length) {
	for (int i = 0; length && i < 2; i++) {
		Page* one = &pages[i];
		if (one->used + length >= one->room) continue;
		memcpy(one->text + one->used, entry, length + 1);
		one->used += length;
		return 1;
	}
	return 0;
}

static void write_page(Page* one, char* into) {
	one->used += (size_t)snprintf(one->text + one->used, 8, "|%06u", told);
	memcpy(into, one->text, one->used + 1);
}

static void tell(void) {
	static Page pages[2];
	static char entry[256], line[200];
	Prompt now_shown[MOST_TOLD], changed[MOST_TOLD];
	int places[MOST_TOLD];
	int count = 0, changes = 0, close = 0, is_told[MOST_TOLD] = { 0 };
	AcquireSRWLockExclusive(&lock);
	ULONGLONG now = GetTickCount64();
	for (int i = 0; i < MOST_PROMPTS; i++) {
		Prompt* one = &prompts[i];
		if (!one->prompt) continue;
		int is_shown = is_taken(one) && (one->full || (one->shown && (one->loose || now - one->refreshed <= OLD)));
		if (is_shown && count < MOST_TOLD) {
			places[count] = i;
			now_shown[count++] = *one;
			if (one->full) one->full--;
		}
		if (!is_shown) one->is_told = 0;
		if (is_shown && one->code == CLOSE_LOOK) close = 1;
		if (is_shown != one->was_shown && changes < MOST_TOLD) {
			one->was_shown = is_shown;
			changed[changes++] = *one;
			one->furthest = 0;
		}
	}
	Row now_rows[MOST_ROWS];
	int rows_now = rows_count;
	memcpy(now_rows, rows, sizeof rows);
	ReleaseSRWLockExclusive(&lock);
	look_close(close);
	told = told % 999999 + 1;
	pages[0].room = label_room - 8;
	pages[0].used = (size_t)snprintf(pages[0].text, sizeof pages[0].text, MARK "%06u|" VERSION, told);
	pages[1].room = more_label ? more_room - 8 : 0;
	pages[1].used = (size_t)snprintf(pages[1].text, sizeof pages[1].text, MORE_MARK "%06u", told);
	for (int i = 0; i < count; i++) is_told[i] = add_entry(pages, entry, describe(&now_shown[i], entry, sizeof entry));

	for (int i = 0; i < rows_now; i++) {
		Row* one = &now_rows[i];
		uint32_t same = 0;
		for (int k = 0; k < i; k++) same += now_rows[k].command == one->command;
		size_t length = (size_t)snprintf(entry, sizeof entry, "|%08x,-,4%.1s,0,0,1,100%s%s", ROW_CODE | same << 16 | one->command, one->button ? &one->button : "", one->words[0] ? "," : "", one->words);
		add_entry(pages, entry, length);
	}

	Lens* far_ones[MOST_FAR];
	int far_count = pick_far(far_ones);
	for (int i = 0; i < far_count; i++) {
		size_t length = (size_t)snprintf(entry, sizeof entry, "|%08x,%ld,%ld,%ld,0,0,0,0,0,#1", far_ones[i]->name, whole(1000 * far_ones[i]->at[0]), whole(1000 * far_ones[i]->at[1]), whole(1000 * far_ones[i]->at[2]));
		add_entry(pages, entry, length);
	}

	AcquireSRWLockExclusive(&lock);
	for (int i = 0; i < count; i++) {
		Prompt* one = &prompts[places[i]];
		if (one->prompt != now_shown[i].prompt || one->code != now_shown[i].code) continue;
		one->is_told = is_told[i];
		memcpy(one->at, now_shown[i].at, sizeof one->at);
		one->kind = now_shown[i].kind;
		one->button = now_shown[i].button;
		one->ms = now_shown[i].ms;
		one->has_place = now_shown[i].has_place;
		one->in_corner = now_shown[i].in_corner;
		if (one->has_place) for (int k = 0; k < 3; k++) one->trail[one->trail_count % TRAIL][k] = whole(1000 * one->at[k]);
		if (one->has_place) one->trail_count++;
	}
	ReleaseSRWLockExclusive(&lock);
	for (int i = 0; i < changes && lines < MOST_LINES; i++, lines++) {
		char what[160];
		snprintf(what, sizeof what, "gone, held up to %ld%%", whole(changed[i].furthest * 100));
		if (changed[i].was_shown && !describe(&changed[i], what, sizeof what)) strcpy(what, "shown, but it has no place");
		snprintf(line, sizeof line, "%08x %s %s", changed[i].code, changed[i].was_shown ? WHERE[changed[i].where] : "", what);
		say(line);
	}
	write_page(&pages[0], label);
	if (more_label) write_page(&pages[1], more_label);
}

static void tell_rows(void) {
	Row now_there[MOST_ROWS];
	char text[160];
	AcquireSRWLockExclusive(&lock);
	int count = rows_changed ? rows_count : -1;
	rows_changed = 0;
	memcpy(now_there, rows, sizeof rows);
	ReleaseSRWLockExclusive(&lock);
	if (count == 0 && lines < MOST_LINES) { say("no more rows"); lines++; }
	for (int i = 0; i < count && lines < MOST_LINES; i++, lines++) {
		snprintf(text, sizeof text, "row %d of %d [%s] command %u, button %.1s, odd %08x", i + 1, count, now_there[i].words, now_there[i].command, now_there[i].button ? &now_there[i].button : "-", now_there[i].odd);
		say(text);
	}
}

static void tell_new(void) {
	uint32_t codes[64];
	AcquireSRWLockExclusive(&lock);
	int count = fresh_count;
	memcpy(codes, fresh, sizeof codes);
	fresh_count = 0;
	ReleaseSRWLockExclusive(&lock);
	for (int i = 0; i < count; i++) {
		char text[96];
		snprintf(text, sizeof text, "action %08x shows a prompt", codes[i]);
		say(text);
	}
}

static int read_line(const uint8_t* from, char* into) {
	char all[MOST_READ + 1] = { 0 };
	int length = 0;
	into[0] = 0;
	while (from && length < MOST_READ && (int)strlen(all) == length) {
		int part = 64 - (int)((uintptr_t)(from + length) & 63);
		if (part > MOST_READ - length) part = MOST_READ - length;
		if (!read_at(GetCurrentProcess(), from + length, all + length, part)) return 0;
		length += part;
	}
	strip_words(all, (int)strlen(all), into);
	return 1;
}

static int read_menu(uint8_t* menu, Choice* into) {
	static uint8_t from[MOST_CHOICES * MENU_ROW], again[sizeof from];
	HANDLE self = GetCurrentProcess();
	if (!menu_panel || !read_at(self, base + MENU, menu, MENU_SIZE) || menu[MENU_SHOWN] != 1) return 0;
	int count = *(int*)(menu + MENU_COUNT) - MENU_EMPTY - (menu[MENU_PADDED] == 1 ? MENU_EMPTY : 0);
	const uint8_t* rows_at = *(uint8_t**)(menu + MENU_ROWS);
	if (count < 1 || count > MOST_CHOICES || !rows_at) return 0;
	rows_at += MENU_EMPTY * MENU_ROW;
	size_t size = (size_t)count * MENU_ROW;
	if (!read_at(self, rows_at, from, size)) return 0;
	memset(into, 0, MOST_CHOICES * sizeof *into);
	for (int i = 0; i < count; i++) {
		const uint8_t* row = from + i * MENU_ROW;
		if (!read_line(*(uint8_t**)row, into[i].words) || (!into[i].words[0] && !read_line(*(uint8_t**)(row + 8), into[i].words))) return 0;
		into[i].on = row[MENU_ROW_ON] != 0;
	}
	return read_at(self, rows_at, again, size) && !memcmp(from, again, size) ? count : 0;
}

static void tell_menu(void) {
	static uint8_t menu[MENU_SIZE];
	static Choice found[MOST_CHOICES];
	static int missed;
	char text[300], entry[MOST_WORDS + 16], line[160];
	int count = read_menu(menu, found);

	if (!count && menu_was_open && menu_panel && menu[MENU_SHOWN] == 1 && missed++ < 10) return;
	missed = 0;
	if (count != choices_count || memcmp(found, choices, (size_t)count * sizeof *found) || !menu_was_open) {
		memcpy(choices, found, sizeof choices);
		choices_count = count;
		choices_next = 0;
		if (count) menu_number = menu_number % 9999 + 1;
		for (int i = 0; i < count && lines < MOST_LINES; i++, lines++) {
			snprintf(line, sizeof line, "list %u, row %d of %d [%s] %s", menu_number, i + 1, count, found[i].words, found[i].on ? "" : "off");
			say(line);
		}
	}
	LONG done = InterlockedExchange(&menu_done, -1);
	if (done >= 0 && lines < MOST_LINES) { snprintf(line, sizeof line, "row %ld was chosen", done + 1); say(line); lines++; }
	if (!count) {
		if (menu_was_open && lines < MOST_LINES) { say("the list is closed"); lines++; }
		InterlockedExchange(&menu_focus, -1);
	}
	menu_was_open = count > 0;
	if (!menu_label) return;
	size_t used = (size_t)snprintf(text, sizeof text, MENU_MARK "%06u|%d", told, count > 0);
	if (count) {
		float at[3], aside[2] = { 2000 / 3840.0f, 600 / 2160.0f };
		int in_world = menu[MENU_IN_WORLD] == 1;
		LONG focus = menu_focus;
		if (focus < 0 || focus >= count) focus = *(LONG*)(menu + MENU_FOCUS) - MENU_EMPTY;
		if (focus < 0 || focus >= count) focus = 0;
		memcpy(at, menu + MENU_POINT, sizeof at);
		if (in_world) memcpy(aside, menu + MENU_ASIDE, sizeof aside);
		if (in_world) used += (size_t)snprintf(text + used, sizeof text - used, ",%ld,%ld,%ld", whole(1000 * at[0]), whole(1000 * at[1]), whole(1000 * at[2]));
		else used += (size_t)snprintf(text + used, sizeof text - used, ",-");
		used += (size_t)snprintf(text + used, sizeof text - used, ",%ld,%ld|%u,%d,%ld", whole(10000 * aside[0]), whole(10000 * aside[1]), menu_number, count, focus);
		for (int i = 0; i < count; i++) {
			int which = choices_next % count;
			size_t length = (size_t)snprintf(entry, sizeof entry, "|%d %d %s", which, choices[which].on, choices[which].words);
			if (used + length >= menu_room - 8) break;
			memcpy(text + used, entry, length + 1);
			used += length;
			choices_next = which + 1;
		}
	}
	used += (size_t)snprintf(text + used, 8, "|%06u", told);
	memcpy(menu_label, text, used + 1);
}

static int hash_file(const wchar_t* path, char* into) {
	static uint8_t part[1 << 16];
	uint8_t sum[32];
	DWORD got = 0;
	BCRYPT_HASH_HANDLE hash = NULL;
	HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
	if (file == INVALID_HANDLE_VALUE) return 0;
	int ok = BCryptCreateHash(BCRYPT_SHA256_ALG_HANDLE, &hash, NULL, 0, NULL, 0, 0) == 0;
	while (ok && (ok = ReadFile(file, part, sizeof part, &got, NULL)) != 0 && got) ok = BCryptHashData(hash, part, got, 0) == 0;
	ok = ok && BCryptFinishHash(hash, sum, sizeof sum, 0) == 0;
	if (hash) BCryptDestroyHash(hash);
	CloseHandle(file);
	for (int i = 0; ok && i < 32; i++) snprintf(into + 2 * i, 3, "%02x", sum[i]);
	return ok;
}

static void name_mod(const wchar_t* path, int started, char* into) {
	wchar_t name[MAX_PATH];
	const wchar_t* slash = wcsrchr(path, L'\\');
	wcscpy(name, slash ? slash + 1 : path);
	wchar_t* end = wcsrchr(name, L'.');
	if (!end) end = name + wcslen(name);
	*end = 0;
	for (int i = 0; started && i < 2; i++) {
		wchar_t* at = end;
		while (at > name && at[-1] >= L'0' && at[-1] <= L'9') at--;
		if (at == end || at - 1 <= name || at[-1] != L'-') break;
		end = at - 1;
		*end = 0;
	}
	name[MOD_NAME] = 0;
	int length = WideCharToMultiByte(CP_UTF8, 0, name, -1, into, MOD_NAME * 3 + 1, NULL, NULL);
	if (length <= 0) strcpy(into, "?");
}

static int is_beside_host(const wchar_t* path) {
	const wchar_t* slash = wcsrchr(path, L'\\');
	size_t length = slash ? (size_t)(slash - path) + 1 : 0;
	return length && host_folder[length] == 0 && _wcsnicmp(path, host_folder, length) == 0;
}

static void look_at_mods(void) {
	static HMODULE all[2048];
	static Mod found[MOST_MODS];
	DWORD bytes = 0;
	int count = 0;
	if (!K32EnumProcessModules(GetCurrentProcess(), all, sizeof all, &bytes)) return;
	if (bytes > sizeof all) bytes = sizeof all;
	for (DWORD i = 0; i < bytes / sizeof *all && count < MOST_MODS; i++) {
		HMODULE kept;
		wchar_t path[MAX_PATH];
		if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCWSTR)all[i], &kept)) continue;
		DWORD length = GetModuleFileNameW(kept, path, MAX_PATH);
		int beside = length && length < MAX_PATH && is_beside_host(path);
		if (beside || GetProcAddress(kept, "larp_mod_main")) {
			Mod* one = &found[count++];
			memset(one, 0, sizeof *one);
			one->module = kept;
			one->started = !beside;
			memset(one->hash, '0', 64);
			name_mod(length && length < MAX_PATH ? path : L"?", !beside, one->name);

			const Mod* before = NULL;
			for (int j = 0; j < mods_count && !before; j++)
				if (mods[j].module == kept && strcmp(mods[j].name, one->name) == 0) before = &mods[j];
			if (before) memcpy(one->hash, before->hash, sizeof one->hash);
			else if (!beside) hash_file(path, one->hash);
		}
		FreeLibrary(kept);
	}
	AcquireSRWLockExclusive(&mods_lock);
	memcpy(mods, found, sizeof mods);
	mods_count = count;
	ReleaseSRWLockExclusive(&mods_lock);
}

static DWORD WINAPI watch_mods(void* with) {
	LONG mine = (LONG)(LONG_PTR)with;
	AcquireSRWLockExclusive(&looking);
	while (watch == mine) {
		look_at_mods();
		for (int i = 0; i < LOOK_EVERY / 100 && watch == mine; i++) Sleep(100);
	}
	ReleaseSRWLockExclusive(&looking);
	return 0;
}

static void tell_mods(void) {
	char text[300];
	Mod one;
	AcquireSRWLockShared(&mods_lock);
	int count = mods_count, which = count ? (int)(mods_told % count) : 0;
	one = mods[which];
	ReleaseSRWLockShared(&mods_lock);
	if (!count) return;
	mods_told = mods_told % 999999 + 1;
	size_t length = (size_t)snprintf(text, sizeof text, MODS_MARK "%06u|%d/%d|%d|%s|%s|%06u", mods_told, which + 1, count, one.started, one.name, one.hash, mods_told);
	if (length < mods_room) memcpy(mods_label, text, length + 1);
}

static void turn_off(void) {
	say("the resource is gone: off, all is the game's");
	AcquireSRWLockExclusive(&lock);
	is_ours = 0;
	for (int i = 0; i < MOST_HELD; i++) held[i].on = 0;
	for (int i = 0; i < MOST_PROMPTS; i++) prompts[i].is_told = 0;
	rows_count = next_count = rows_changed = 0;
	ReleaseSRWLockExclusive(&lock);
	hear_hidden("");
	give_back();
	give_menu_back();
	menu_was_open = choices_count = 0;
	look_at_lenses(0);
	look_close(0);
}

static void tick(void* with) {
	(void)with;
	if (!page) return;
	tell_new();
	ULONGLONG now = GetTickCount64();
	if (now >= next_look) {
		next_look = now + 1000;
		find_labels();
	}
	static ULONGLONG before;
	if (quiet < QUIET_FOR) quiet += now - before < 100 ? (int)(now - before) : 100;
	before = now;
	hear();
	if (is_away()) {
		if (InterlockedExchange(&is_on, 0)) turn_off();
		return;
	}
	if (!InterlockedExchange(&is_on, 1)) say("the resource is there: on");
	look_at_lenses(1);
	if (label) tell();
	tell_menu();
	tell_rows();
	if (mods_label && now >= next_mod) {
		next_mod = now + MODS_EVERY;
		tell_mods();
	}
}

static int put(uint8_t* at, const void* bytes, int count) { memcpy(at, bytes, count); return count; }

static void write_jump(uint8_t* at, const void* to) {
	at += put(at, "\x48\xb8", 2);
	at += put(at, &to, 8);
	put(at, "\xff\xe0", 2);
}

static void write_call(uint8_t* at, const void* to, int in_rdi) {
	at += put(at, in_rdi ? "\x48\x83\xec\x38\x48\x89\x7c\x24\x20\x48\xb8" : "\x48\x83\xec\x38\x48\x89\x74\x24\x20\x48\xb8", 11);
	at += put(at, &to, 8);
	put(at, "\xff\xd0\x48\x83\xc4\x38\xc3", 7);
}

static int point_call_at(uint8_t* site, int32_t from, int32_t to) {
	volatile LONG* target = (volatile LONG*)(site + 1);
	DWORD before, unused;
	if (!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &before)) return 0;
	int done = InterlockedCompareExchange(target, to, from) == from;
	VirtualProtect(site, 5, before, &unused);
	FlushInstructionCache(GetCurrentProcess(), site, 5);
	return done;
}

static int point_slot_at(int which, const void* from, const void* to) {
	uint8_t** slot = (uint8_t**)(base + FADE_SLOTS) + which;
	DWORD before, unused;
	if (!VirtualProtect(slot, 8, PAGE_READWRITE, &before)) return 0;
	int done = InterlockedCompareExchangePointer((void* volatile*)slot, (void*)to, (void*)from) == from;
	VirtualProtect(slot, 8, before, &unused);
	return done;
}

static int put_back_fades(void) { return point_slot_at(0, (void*)on_fade, base + FADE) & point_slot_at(1, (void*)on_faded, base + FADED); }

static int put_back(int count) {
	int all = 1;
	for (int i = 0; i < count; i++) all &= point_call_at(base + CALL_AT[i], new_target[i], old_target[i]);
	return all;
}

static void unload(void* with) {
	(void)with;
	if (!page) return;
	InterlockedIncrement(&watch);
	InterlockedExchange(&is_close, 0);
	look_at_lenses(0);
	if (put_back(CALLS) & put_back_fades()) say("the game's calls are back as they were");
	else say("a call of the game was changed by someone else, left alone");
	give_menu_back();
	hear_hidden("");
	give_back();
	AcquireSRWLockExclusive(&lock);
	is_ours = 0;
	for (int i = 0; i < MOST_HELD; i++) held[i].on = 0;
	ReleaseSRWLockExclusive(&lock);
	if (label) {

		memset(label + sizeof MARK - 1, ' ', label_room - (sizeof MARK - 1));
		label = NULL;
	}
	if (more_label) {
		memset(more_label + sizeof MORE_MARK - 1, ' ', more_room - (sizeof MORE_MARK - 1));
		more_label = NULL;
	}
	if (menu_label) {
		memset(menu_label + sizeof MENU_MARK - 1, ' ', menu_room - (sizeof MENU_MARK - 1));
		menu_label = NULL;
	}
	if (mods_label) {
		memset(mods_label + sizeof MODS_MARK - 1, ' ', mods_room - (sizeof MODS_MARK - 1));
		mods_label = NULL;
	}
	page = NULL;
}

static void find_host_folder(void) {
	HMODULE owner;
	if (!GetModuleHandleExW(6, (LPCWSTR)host->log, &owner)) return;
	DWORD length = GetModuleFileNameW(owner, host_folder, MAX_PATH);
	wchar_t* slash = length && length < MAX_PATH ? wcsrchr(host_folder, L'\\') : NULL;
	if (slash) slash[1] = 0;
	else host_folder[0] = 0;
}

__declspec(dllexport) void larp_mod_main(const Host* given) {
	if (!given || given->size < sizeof(Host) || given->version < 4) return;
	host = given;
	base = find_game(GetCurrentProcess());
	if (!base) {
		say("not the game version this was made for (1.0.2.1), or already changed: doing nothing");
		return;
	}

	HMODULE self;
	if (!GetModuleHandleExW(5, (LPCWSTR)unload, &self)) { say("could not stay in memory: doing nothing"); return; }
	uint8_t* got = take_page_near();
	if (!got) { say("no room near the game: doing nothing"); return; }
	write_jump(got + 0x40 * ON_ACTION, on_action);
	write_jump(got + 0x40 * ON_WORLD, on_world);
	write_jump(got + 0x40 * ON_MAKE, on_make);
	write_jump(got + 0x40 * ON_FOCUS_WORLD, on_focus_world);
	write_jump(got + 0x40 * ON_FOCUS_MAKE, on_focus_make);
	write_jump(got + 0x40 * ON_END, on_end);
	write_jump(got + 0x40 * ON_ROWS_END, on_rows_end);
	write_jump(got + 0x40 * ON_VIEW, on_view);
	write_jump(got + 0x40 * ON_MENU, on_menu);
	for (int i = ON_SHOW; i <= ON_SHOW_JUMP; i++) write_jump(got + 0x40 * i, on_show);
	write_jump(got + 0x40 * ON_TAB, on_tab);
	write_call(got + 0x40 * ON_LIST, on_list, 0);
	write_call(got + 0x40 * ON_OLD_LIST, on_old_list, 0);
	write_call(got + 0x40 * ON_FOCUS_LIST, on_focus_list, 1);
	write_call(got + 0x40 * ON_TAP, on_tap, 0);
	write_call(got + 0x40 * ON_HOLD, on_hold, 0);
	write_call(got + 0x40 * ON_BUTTONS, on_buttons, 0);
	DWORD unused;
	if (!VirtualProtect(got, 0x1000, PAGE_EXECUTE_READ, &unused)) { say("our code cannot run: doing nothing"); return; }
	FlushInstructionCache(GetCurrentProcess(), got, 0x1000);
	memset(prompts, 0, sizeof prompts);
	memset(lenses, 0, sizeof lenses);
	rows_count = next_count = is_map = 0;
	next_look = 0;
	press_label = 0;
	press_heard = 0;
	hidden_count = touched_count = 0;
	quiet = QUIET_FOR;
	last_number = ~0u;
	is_on = 0;
	menu_panel = NULL;
	menu_focus = menu_done = -1;
	is_gone = menu_was_open = choices_count = 0;
	find_host_folder();
	for (int i = 0; i < CALLS; i++) {
		uint8_t* site = base + CALL_AT[i];
		old_target[i] = (int32_t)(CALL_TO[i] - CALL_AT[i] - 5);
		new_target[i] = (int32_t)(got + 0x40 * i - (site + 5));
		if (!point_call_at(site, old_target[i], new_target[i])) {
			put_back(i);
			say("a call of the game could not be changed: doing nothing");
			return;
		}
	}
	if (!point_slot_at(0, base + FADE, (void*)on_fade) || !point_slot_at(1, base + FADED, (void*)on_faded)) {
		put_back(CALLS);
		put_back_fades();
		say("a function of the game could not be changed: doing nothing");
		return;
	}
	page = got;
	HANDLE thread = CreateThread(NULL, 0, watch_mods, (void*)(LONG_PTR)InterlockedIncrement(&watch), 0, NULL);
	if (thread) CloseHandle(thread);
	else say("cannot look at the mods");
	host->on_unload(unload, NULL);
	host->on_tick(tick, NULL);
	say("ready, version " VERSION);
}
