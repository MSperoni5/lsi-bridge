#pragma warning(disable : 4152)
#include <windows.h>
#include <bcrypt.h>
#include <psapi.h>
#include <limits.h>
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

#define VERSION "1.4.1"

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
#define MARK_PART 0x76C100u

static const uint32_t BOX_KINDS[] = { 0x631AD00, 0x6310470, 0x63100A0 };

#define SET_DOOR 0x3CD5FF0u
#define FIND_DOOR 0x135EE10u
#define DOOR_FLAGS 0x34
#define DRIVE_DOOR 0x3CD6F20u
#define MOVE_DOOR 0x3CD6F80u
#define DOOR_MODE 0x100
#define DOOR_AJAR 0xEAu
#define DOOR_ASKED 0x78
#define DOOR_ABOVE 0x80
#define ABOVE 5
#define DOOR_LOCKED 0x1u
#define DOOR_PICKED 0x80000u
#define DOOR_STUCK 0x200000u

#define SET_TRAIT 0x1267370u
#define FIND_TRAITS 0x4EF6280u
#define TRAITS_LOCK 0xAAD44E0u
#define OWN_CHARACTER 0xAB56E38u
#define OWN_CAR 0xAB760C8u
#define CAR_SIGNS 0x4E24670u
#define CAR_FREE 17
#define CAR_PACE 0x4DB7A10u
#define CAN_SWITCH 0x2838000u
#define HAND_SIGNS 0x4F3A1D0u
#define ARMED_SIGNS 0x4E63D10u
#define FIND_AIMED 0x103CD40u
#define FIND_HELD_BACK 0x103B2F0u
#define IS_HELD_BACK 0xD1BB00u
#define ENTER_AREA 0x1D79350u
#define PUT_AWAY 59
#define AREA_RULE 0x5778D0u
#define CHARACTER_NUMBER 0x9C
#define TRAITS_ASKED 0x10
#define TRAITS 1116
#define MOST_TRAITS 16
#define FIND_TAB 0x5918F0u
#define TAB_BAR 0x1C8
#define BAR_FIRST 0x338
#define BAR_NOW 0x33C
#define PART_PARENT 0x70
#define PART_NAME 0x134
#define PART_WANTED 0x154
#define PART_SEEN 0x155
#define PART_ALPHA 0x157
#define PART_COUNT 0x16C
#define PART_PARTS 0x170
#define A_PANEL 0x3600e583u
#define A_CANVAS 0xd22f2fa3u
#define A_SCROLLER 0x45cba9cbu
#define A_STACK 0xeee92d9fu

enum { ON_ACTION, ON_WORLD, ON_LIST, ON_OLD_LIST, ON_MAKE, ON_FOCUS_LIST, ON_FOCUS_WORLD, ON_FOCUS_MAKE, ON_END, ON_TAP, ON_HOLD, ON_BUTTONS, ON_ROWS_END, ON_VIEW, ON_MENU, ON_SHOW, ON_SHOW_NEW, ON_SHOW_JUMP, ON_TAB, ON_AREA, ON_AIMED, ON_HELD_BACK, ON_MAY_FIRE, ON_ENTER, CALLS };
static const uint32_t CALL_AT[CALLS] = { 0x504791, 0x6FC1A1, 0x6FC1BF, 0x6FB31E, 0x6FC214, 0x6FBEE0, 0x6FBECC, 0x6FBF33, 0x6FAE80, 0x42CE23, 0x42CE64, 0x226128C, 0xCABDE9, 0x7A4689, 0x2329EC4, 0x66A9D0, 0x1CC01C9, 0x669EE1, 0x2A2F963, 0x5778AC, 0x103B0A4, 0x103B0AC, 0x2C7C246, 0x40F33A4 };

static uint8_t call_start(int which) { return which == ON_SHOW_JUMP ? 0x85 : 0xe8; }
static const uint32_t CALL_TO[CALLS] = { APPLY_PROMPT, DRAW_IN_WORLD, DRAW_IN_LIST, DRAW_IN_LIST, MAKE_IN_WORLD, DRAW_IN_LIST, DRAW_FOCUS_WORLD, MAKE_FOCUS_WORLD, DRAW_FOCUS, RUN_PRESS, RUN_PRESS, DRAW_IN_LIST, END_ROWS, TURN_VIEW, SAY_WHAT, SHOW_PART, SHOW_PART, SHOW_PART, FIND_TAB, AREA_RULE, FIND_AIMED, FIND_HELD_BACK, IS_HELD_BACK, ENTER_AREA };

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
#define UP_AND_DOWN 0x11e33690u
#define SIDE_TO_SIDE 0x7f725989u
#define PRESS_DONE 0x11
#define PRESS_PROGRESS 0x14
#define STILL 4
#define DONE 2
#define HOLD_MS 0x38
#define HOLD_SIZE 0x58
#define DRAWN_ID 0
#define DRAWN_PROGRESS 0x10
#define DRAWN_NEXT 0xC
#define DRAWN_ORDER 0x88
#define HINTS 0x78AEEE0u
#define HINTS_ASKS 0x20
#define HINTS_ASKED 0x28
#define SIDE_BY_SIDE 1

#define MOST_PROMPTS 64
#define MOST_TOLD 12
#define MOST_LENSES 32
#define MOST_FAR 8
#define LENS_AGAIN 100
#define LENS_NEAR 0.5f
#define MOST_ROWS 12
#define ROW_CODE 0xf0000000u
#define NAME_CODE 0xe0000000u
#define MOST_WORDS 48
#define MOST_SIGNS 2
#define WITH_SIGNS (MOST_WORDS + 6 + 9 * MOST_SIGNS)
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

#define HIDE_MORE_MARK "lsi_hide2 "

#define ALLOW_MARK "lsi_allow "
#define ALLOW_NAME "LARP_FREEMODE_ALLOW"
#define MOST_ALLOWED 16

#define TRAITS_MARK "lsi_own "
#define DOORS_MARK "lsi_doors"

#define MOVE_MARK "lsi_move "
#define AJAR_MARK "lsi_ajar "
#define MOST_MOVES 12
#define MOVE_AGAIN 1000
#define DRIVE_TRIES 3
#define MOVE_TRIES 8
#define MOVED 60
#define AJAR_EACH 200
#define MOST_TRIES 3

#define GONE_MARK "|0|off"

#define MENU_MARK "lsi_menu "
#define MOST_CHOICES 60

#define WORDS_MARK "lsi_words "

#define GAMES_MARK "lsi_games "
#define MOST_GAMES 2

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
#define WHEEL_STEP 90.0f
#define SCROLLS 'v'
#define STICK_OWED 0.15f

typedef struct {
	uint8_t* prompt;
	uint64_t id;
	uint32_t code;
	int drawn;
	int shown, was_shown;
	int where;
	int in_world;
	int in_list;
	int order, next;
	int loose;
	float progress, furthest;
	int full;
	float at[3];
	int kind;
	char button;
	char more[4];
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
static char* words_label;
static size_t words_room;
static char* games_label;
static size_t games_room;
static char* ajar_label;
static size_t ajar_room;
static volatile LONG is_gone;

#define QUIET_FOR 1500
static int quiet = QUIET_FOR;
static uint32_t last_number = ~0u;
static int is_away(void) { return quiet >= QUIET_FOR; }
static int is_halted;
static volatile LONG is_on;
static uint8_t* volatile menu_panel;
static uint8_t menu_alpha;
static uint8_t* menu_type;
static volatile LONG menu_focus = -1;
static volatile LONG menu_done = -1;
typedef struct { char words[WITH_SIGNS]; uint8_t on; } Choice;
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

#define BY_MOVE 1
#define BY_WHEEL 2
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

static size_t read_text(const uint8_t* at, char* into) {
	HANDLE self = GetCurrentProcess();
	size_t end = 0;
	if (at && read_at(self, at, into, 255)) end = strnlen(into, 255);
	else for (; at && end < 255 && read_at(self, at + end, into + end, 1) && into[end]; end++);
	into[end] = 0;
	return end;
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

static int is_repeated(const uint8_t* prompt);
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

	int ours = one && is_taken(one) && (press_kind(prompt) != 2 || one->in_list || is_phone || is_repeated(prompt));
	if (one && drawn) {
		one->id = *(uint64_t*)(drawn + DRAWN_ID);
		one->drawn = shown;
		one->where = where;
		one->order = *(int*)(drawn + DRAWN_ORDER);
		one->next = drawn[DRAWN_NEXT];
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

static void strip_words(const char* all, int length, char* into, int colours) {
	int count = 0, i = 0, is_in = 0;
	while (i < length && all[i] && count <= MOST_WORDS) {
		const char* end = all[i] == '~' ? strchr(all + i + 1, '~') : NULL;
		if (end) {
			const char* mark = all + i + 1;
			int is_grey = !strncmp(mark, "COLOR_GREY", 10);
			if (colours && is_grey != is_in && (is_grey || end - mark == 1 || !strncmp(mark, "COLOR_", 6))) {
				is_in = is_grey;
				if (!is_in && count && into[count - 1] == '{') count--;
				else if (is_in && count && into[count - 1] == '}') count--;
				else into[count++] = is_in ? '{' : '}';
			}
			i = (int)(end - all) + 1;
			continue;
		}
		char letter = (uint8_t)all[i] < ' ' || all[i] == '|' ? ' ' : all[i];
		if (colours && (letter == '{' || letter == '}')) letter = ' ';
		i++;
		if (letter != ' ' || (count && into[count - 1] != ' ')) into[count++] = letter;
	}
	if (count > MOST_WORDS) for (count = MOST_WORDS; count && ((uint8_t)into[count] & 0xC0) == 0x80; count--);
	while (count && into[count - 1] == ' ') count--;
	into[count] = 0;
}

static int is_pool(uint8_t* about) {
	uint8_t* pool;
	HANDLE self = GetCurrentProcess();
	return read_at(self, base + BLIPS, &pool, 8) && pool && read_at(self, pool, about, 0x38) && *(uint8_t**)about && *(uint8_t**)(about + 0x28)
		&& *(uint32_t*)(about + 8) == BLIP_SIZE && *(uint32_t*)(about + 0xC) < 0x10000;
}

static uint32_t find_picture(uint32_t number) {
	uint8_t about[0x38];
	if (!number || !is_pool(about)) return 0;
	const uint32_t* flags = *(uint32_t**)(about + 0x28);
	uint32_t count = *(uint32_t*)(about + 0xC), mask = *(uint32_t*)(about + 0x30);
	for (uint32_t i = 0; i < count; i++) {
		const uint8_t* blip = *(uint8_t**)about + (size_t)i * BLIP_SIZE;
		if ((flags[i] & mask) == mask && *(uint32_t*)(blip + BLIP_NAME) == number) return *(uint32_t*)(blip + BLIP_PICTURE);
	}
	return 0;
}

static void add_sign(const char* all, char* into) {
	char signs[4 + 9 * MOST_SIGNS] = { 0 };
	size_t used = 0, length = strlen(into);
	char sign = strstr(all, "~BLIP_STYLE_PARTNER_") ? '3' : strstr(all, "~BLIP_PICKER_") ? '2' : 0;
	if (sign) used = (size_t)snprintf(signs, sizeof signs, "#%c", sign);
	for (const char* at = all; !sign && used < 9 * MOST_SIGNS;) {
		while (*at == ' ') at++;
		const char* end = *at == '~' ? strchr(at + 1, '~') : NULL;
		if (!end) break;
		const char* rest = !strncmp(at, "~BLIP_", 6) ? at + 6 : !strncmp(at, "~LBLIP_", 7) ? at + 7 : NULL;
		uint32_t name = 0;
		if (rest && *rest >= '0' && *rest <= '9') name = find_picture((uint32_t)strtoul(rest, NULL, 10));
		else if (rest) {
			for (const char* letter = at + 1; letter < end; letter++) {
				name += (uint8_t)*letter;
				name += name << 10;
				name ^= name >> 6;
			}
			name += name << 3;
			name ^= name >> 11;
			name += name << 15;
		}
		if (name) used += (size_t)snprintf(signs + used, sizeof signs - used, "#%08x", name);
		at = end + 1;
	}
	if (!used) return;
	if (length) signs[used++] = ' ';
	memmove(into + used, into, length + 1);
	memcpy(into, signs, used);
}

static void read_words(const uint8_t* from, char* into, int colours) {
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
	strip_words(all, length, into, colours);
	add_sign(all, into);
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
	int is_move = what == WM_MOUSEMOVE && is_close & BY_MOVE, is_wheel = what == WM_MOUSEWHEEL && is_close & BY_WHEEL;
	if (code == HC_ACTION && (is_move || is_wheel) && !(move->flags & LLMHF_INJECTED)) {
		GetWindowThreadProcessId(GetForegroundWindow(), &owner);
		if (owner != GetCurrentProcessId()) return CallNextHookEx(NULL, code, what, with);
		if (is_wheel) add_move(0, (float)(short)HIWORD(move->mouseData) / -WHEEL_DELTA * WHEEL_STEP);
		else if (GetCursorPos(&from)) add_move((float)(move->pt.x - from.x), (float)(move->pt.y - from.y));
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

static void look_told(LONG how) {
	char text[96];
	if (!how || lines >= MOST_LINES) return;
	snprintf(text, sizeof text, "%s: the mouse moved %ld points, the stick up to %ld%%", how & BY_MOVE ? "looked from close by" : "scrolled", whole(mouse_total), whole(stick_most * 100));
	say(text);
	lines++;
}

static void look_close(int close) {
	if (close != is_close) {
		look_told(is_close);
		AcquireSRWLockExclusive(&moving);
		owed[0] = owed[1] = stick[0] = stick[1] = mouse_total = stick_most = 0;
		stick_at = 0;
		ReleaseSRWLockExclusive(&moving);
	}
	InterlockedExchange(&is_close, close);
	if (!close || InterlockedCompareExchange(&is_heard, 1, 0)) return;
	HANDLE thread = CreateThread(NULL, 0, hear_mouse, NULL, 0, NULL);
	if (thread) CloseHandle(thread);
	else InterlockedExchange(&is_heard, 0);
}

static uint8_t* stands_for(uint8_t* focus) { return *(uint8_t**)(focus + FOCUS_PROMPT); }

static char name_words[WITH_SIGNS], next_name[WITH_SIGNS];

static void on_focus_list(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* focus) {
	if (!stands_for(focus) && is_on) {
		char words[WITH_SIGNS] = { 0 };
		if (shown) read_words(focus + PROMPT_WORDS, words, 1);
		AcquireSRWLockExclusive(&lock);
		memcpy(next_name, words, sizeof next_name);
		ReleaseSRWLockExclusive(&lock);
		return;
	}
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

static void buttons_of(const uint8_t* prompt, char* into) {
	int count = *(const int*)(prompt + PROMPT_COMMANDS), many = 0;
	char both = two_ways(prompt);
	memset(into, 0, 5);
	if (both) { into[0] = both; return; }
	for (int i = 0; i < (count > 1 && count <= 4 ? count : 1); i++) {
		char button = button_of(*(const uint16_t*)(prompt + PROMPT_COMMAND + 4 * i));
		if (button && !strchr(into, button)) into[many++] = button;
	}
}

static uint16_t command_of(const uint8_t* prompt) { return *(const uint16_t*)(prompt + PROMPT_COMMAND); }

static int is_repeated(const uint8_t* prompt) {
	return press_kind(prompt) == 2 && *(uint8_t* const*)(prompt + PROMPT_HOLD) && button_of(command_of(prompt));
}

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
	char buttons[5];
	buttons_of(prompt, buttons);
	if (two_ways(prompt)) kind = 2;
	AcquireSRWLockExclusive(&lock);
	Prompt* one = find_prompt(prompt);
	if (one && one->in_list && buttons[1]) kind = 2;
	else if (one && !one->in_list && is_repeated(prompt)) kind = 3;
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
	memcpy(name_words, next_name, sizeof name_words);
	next_name[0] = 0;
	ReleaseSRWLockExclusive(&lock);
}

typedef struct { char words[WITH_SIGNS]; uint16_t command; char button; uint32_t odd, from; int order, next; } Row;
static Row rows[MOST_ROWS], next_rows[MOST_ROWS];
static int rows_count, next_count, rows_changed;

static void on_buttons(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* from) {
	uint8_t about[ROW_SIZE], command[COMMAND_SIZE];
	int ours = 0;
	if (read_at(GetCurrentProcess(), from, about, sizeof about)) {
		uint16_t number = *(uint16_t*)(about + ROW_COMMAND);
		int is_known = read_command(number, command);
		uint32_t button = is_known ? *(uint32_t*)(command + COMMAND_BUTTON) - 0x3000 : 16;
		AcquireSRWLockExclusive(&lock);
		ours = is_on;
		if (ours && shown && next_count < MOST_ROWS) {
			Row* one = &next_rows[next_count++];
			memset(one, 0, sizeof *one);
			about[ROW_ICON] = 0;
			strip_words((char*)about + ROW_WORDS, (int)strlen((char*)about + ROW_WORDS), one->words, 1);
			add_sign((char*)about + ROW_WORDS, one->words);
			one->order = *(int*)(drawn + DRAWN_ORDER);
			one->next = drawn[DRAWN_NEXT];
			one->command = number;
			one->from = button + 0x3000;
			one->odd = *(uint32_t*)(about + ROW_ODD);

			one->button = button < 16 ? (char)('a' + button) : button < 20 && number && !one->odd ? (char)('s' + button - 16) : 0;
			if (!number && one->odd == UP_AND_DOWN) one->button = 'q';
			if (!number && one->odd == SIDE_TO_SIDE) one->button = 'r';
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
	next_count = 0;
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
static struct { uint8_t* part; void* type; uint32_t name; int is_drawing; Hidden as; } touched[MOST_TOUCHED];
static int touched_count, next_touched;
static SRWLOCK hidden_lock = SRWLOCK_INIT;

static struct { uint8_t* part; void* type; uint32_t name; } spoken;

#define MOST_RINGED 8
static struct { uint8_t* part; void* type; uint32_t name, around; } ringed[MOST_RINGED];
static int next_ringed;

static int is_clear(char how) { return how == '~' || how == '+' || how == '*'; }

static int is_hidden(const Hidden* one) {
	for (int i = 0; i < hidden_count; i++) if (hidden[i].around == one->around && hidden[i].how == one->how && (hidden[i].name == one->name || one->how == '*')) return 1;
	return 0;
}

static void set_seen(uint8_t* part, uint8_t is_seen) {
	part[PART_SEEN] = is_seen;
	((void (*)(void*, uint32_t))(base + MARK_PART))(part, 1);
}

static void touch(uint8_t* part, const Hidden* as, int is_drawing) {
	int i = 0;
	while (i < touched_count && touched[i].part != part) i++;
	if (i == MOST_TOUCHED) i = next_touched++ % MOST_TOUCHED;
	touched[i].part = part;
	touched[i].type = *(void**)part;
	touched[i].name = *(uint32_t*)(part + PART_NAME);
	touched[i].is_drawing = is_drawing;
	touched[i].as = *as;
	if (i == touched_count) touched_count++;
}

static void give_back(void) {
	uint8_t about[PART_ALPHA + 1], *clear[MOST_TOUCHED], *drawings[MOST_TOUCHED];
	int count = 0, all = 0, clear_count = 0, drawing_count = 0;
	AcquireSRWLockExclusive(&hidden_lock);
	for (int i = 0; i < touched_count;) {
		if (is_hidden(&touched[i].as)) { i++; continue; }
		uint8_t* part = touched[i].part;
		if (read_at(GetCurrentProcess(), part, about, sizeof about) && *(void**)about == touched[i].type && *(uint32_t*)(about + PART_NAME) == touched[i].name) {
			if (touched[i].is_drawing) drawings[drawing_count++] = part;
			else if (!is_clear(touched[i].as.how)) part[PART_WANTED] = 1;
			else if (!about[PART_ALPHA]) clear[clear_count++] = part;
			count++;
		}
		all++;
		touched[i] = touched[--touched_count];
	}
	ReleaseSRWLockExclusive(&hidden_lock);
	for (int i = 0; i < clear_count; i++) set_alpha(clear[i], 100);
	for (int i = 0; i < drawing_count; i++) {
		const uint8_t* around = part_around(drawings[i]);
		if (drawings[i][PART_WANTED] && (!around || around[PART_SEEN])) set_seen(drawings[i], 1);
	}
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
		if (*from == '|') { if (sscanf(from + 1, "%8x", &around) != 1) continue; }
		else {
			char how = from[1] == '-' || is_clear(from[1]) ? from[1] : 0;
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

#define MOST_AROUND_HIDDEN 12
static int is_in_hidden(const uint8_t* part) {
	int is_in = 0;
	AcquireSRWLockShared(&hidden_lock);
	for (int up = 0; part && hidden_count && !is_in && up < MOST_AROUND_HIDDEN; up++) {
		const uint8_t* around = part_around(part);
		for (int i = 0; around && i < hidden_count; i++) {
			is_in |= hidden[i].how == '-' && hidden[i].name == *(uint32_t*)(part + PART_NAME) && hidden[i].around == *(uint32_t*)(around + PART_NAME);
		}
		part = around;
	}
	ReleaseSRWLockShared(&hidden_lock);
	return is_in;
}

static void on_show(uint8_t* part) {
	const uint8_t* around = part_around(part);
	if (is_in_hidden(around)) return;
	uint32_t name = *(uint32_t*)(part + PART_NAME);
	int is_off = 0;
	char how = 0;
	if (around && hidden_count) {
		uint32_t of = *(uint32_t*)(around + PART_NAME), many = *(uint32_t*)(around + PART_COUNT);
		uint8_t** parts = *(uint8_t***)(around + PART_PARTS);
		AcquireSRWLockExclusive(&hidden_lock);
		for (int i = 0; i < hidden_count; i++) {
			if (hidden[i].around != of) continue;
			if (hidden[i].how == '*') {
				int j = 0;
				while (j < MOST_RINGED && ringed[j].part != part) j++;
				if (j == MOST_RINGED) j = next_ringed++ % MOST_RINGED;
				ringed[j].part = part; ringed[j].type = *(void**)part; ringed[j].name = name; ringed[j].around = of;
				continue;
			}
			if (hidden[i].name == name) {
				is_off = 1;
				how = hidden[i].how;
				if (how != '-') touch(part, &hidden[i], 0);
				if (how == '+') { spoken.type = *(void**)part; spoken.name = name; spoken.part = part; }
			}

			else if (!hidden[i].how) for (uint32_t j = 0; parts && j < many; j++) {
				if (parts[j] && !parts[j][PART_WANTED] && *(uint32_t*)(parts[j] + PART_NAME) == hidden[i].name) touch(parts[j], &hidden[i], 0);
			}
		}
		ReleaseSRWLockExclusive(&hidden_lock);
	}
	if (is_off && !is_clear(how)) {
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

static void allow_scripts(const char* from) {
	static char before[256], now_allowed[MOST_ALLOWED * 9 + 1];
	char list[sizeof now_allowed] = { 0 }, all[sizeof before + sizeof now_allowed];
	uint32_t code;
	int count = 0;
	for (from = strpbrk(from, "|,"); from && count < MOST_ALLOWED; from = strpbrk(from + 1, "|,")) {
		if (sscanf(from + 1, "%8x", &code) == 1) snprintf(list + strlen(list), sizeof list - strlen(list), "%s%08x", count++ ? "," : "", code);
	}
	if (!strcmp(list, now_allowed)) return;
	if (!now_allowed[0]) {
		DWORD length = GetEnvironmentVariableA(ALLOW_NAME, before, sizeof before);
		if (length >= sizeof before) return;
		if (!length) before[0] = 0;
	}
	strcpy(now_allowed, list);
	snprintf(all, sizeof all, "%s%s%s", before, before[0] && list[0] ? "," : "", list);
	SetEnvironmentVariableA(ALLOW_NAME, all[0] ? all : NULL);
	char line[200];
	snprintf(line, sizeof line, "scripts of the game that may start: %s", list[0] ? list : "none of ours any more");
	say(line);
}

typedef struct {
	uint64_t name;
	uint32_t had, was;
	int is_locked, is_changed, is_done, tries;
	int going;
} Door;
static Door* doors;
static int doors_count;
static char doors_heard[LABELS * 256];

static int read_door(uint64_t name, uint32_t* flags, uint32_t* asked, uint32_t* above_it) {
	uint8_t* door = ((uint8_t* (*)(uint64_t))(base + FIND_DOOR))(name);
	HANDLE self = GetCurrentProcess();
	uint32_t above[ABOVE * 2];
	if (!door || !read_at(self, door + DOOR_FLAGS, flags, 4) || !read_at(self, door + DOOR_ASKED, asked, 8) || !read_at(self, door + DOOR_ABOVE, above, sizeof above)) return 0;
	*above_it = 0;
	for (int i = 0; i < ABOVE; i++) *above_it |= above[i * 2];
	return 1;
}

static int is_as_wanted(uint32_t flags, uint32_t above_it, int is_locked) {
	if (is_locked) return above_it & DOOR_LOCKED || ((flags & DOOR_LOCKED) && (flags & (DOOR_PICKED | DOOR_STUCK)) != DOOR_PICKED);
	if (flags & DOOR_STUCK & ~above_it) return 0;
	return above_it & DOOR_LOCKED || !(flags & DOOR_LOCKED) || flags & DOOR_PICKED;
}

static void set_door(uint64_t name, uint32_t bits, uint32_t how, uint32_t no_more) {
	uint64_t given[5] = { name, 0, bits, how, no_more };
	struct { uint64_t* given; uint64_t unused; int count; uint8_t rest[108]; } call = { given, 0, 5, { 0 } };
	((void (*)(void*))(base + SET_DOOR))(&call);
}

static int by_name(const void* one, const void* other) {
	uint64_t a = ((const Door*)one)->name, b = ((const Door*)other)->name;
	return a < b ? -1 : a > b;
}

static void list_doors(const char* from) {
	const uint32_t ours = DOOR_LOCKED | DOOR_PICKED | DOOR_STUCK;
	unsigned long long name;
	uint32_t flags, asked[2], above_it;
	int most = 0, count = 0;
	for (const char* at = from; (at = strpbrk(at, "|,")) != NULL; at++) most++;
	Door* list = most ? calloc(most, sizeof *list) : NULL;
	if (most && !list) return;
	for (const char* at = from; (at = strpbrk(at, "|,")) != NULL; at++) {
		int is_locked = at[1] == '-';
		const char* letters = at + 1 + is_locked;
		if (strspn(letters, "0123456789abcdef") != 16 || sscanf(letters, "%16llx", &name) != 1 || !name) continue;
		list[count].name = name;
		list[count++].is_locked = is_locked;
	}
	if (count) qsort(list, count, sizeof *list, by_name);
	int kept = 0;
	for (int i = 0; i < count; i++) {
		if (kept && list[kept - 1].name == list[i].name) continue;
		list[kept++] = list[i];
	}
	for (int i = 0; i < doors_count; i++) {
		Door* one = &doors[i];
		Door* now = kept ? bsearch(one, list, kept, sizeof *list, by_name) : NULL;
		if (now) {
			int is_locked = now->is_locked;
			*now = *one;
			if (is_locked != one->is_locked) now->is_done = now->tries = 0;
			now->is_locked = is_locked;
		} else if (one->is_changed && read_door(one->name, &flags, asked, &above_it)) {
			set_door(one->name, one->had, one->was, ours & ~one->had);
		}
	}
	free(doors);
	doors = list;
	doors_count = kept;
	strcpy(doors_heard, from);
}

static void hear_doors(const char* from) {
	const uint32_t ours = DOOR_LOCKED | DOOR_PICKED | DOOR_STUCK;
	uint32_t flags, asked[2], above_it, after;
	char line[160];
	if (strcmp(from, doors_heard)) list_doors(from);
	for (Door* one = doors; one < doors + doors_count; one++) {
		if (!read_door(one->name, &flags, asked, &above_it)) continue;
		if (is_as_wanted(flags, above_it, one->is_locked)) { one->is_done = 1; continue; }
		if (one->is_done) one->is_done = one->tries = 0;
		if (one->tries >= MOST_TRIES) continue;
		if (!one->is_changed) {
			one->is_changed = 1;
			one->had = asked[0] & ours;
			one->was = asked[1] & ours;
		}
		int is_again = one->tries++ > 0;
		if (one->is_locked) {
			set_door(one->name, DOOR_LOCKED | DOOR_PICKED | (one->had & DOOR_STUCK), DOOR_LOCKED | (one->was & DOOR_STUCK), DOOR_STUCK & ~one->had);
		} else {

			uint32_t picked = is_again && flags & DOOR_LOCKED ? DOOR_PICKED : 0;
			set_door(one->name, DOOR_LOCKED | DOOR_STUCK | picked, picked, 0);
		}
		if (!read_door(one->name, &after, asked, &above_it) || lines >= MOST_LINES) continue;
		snprintf(line, sizeof line, "door %016llx: flags %x -> %x, %s%s", (unsigned long long)one->name, flags, after, is_as_wanted(after, above_it, one->is_locked) ? "" : "still not ", one->is_locked ? "locked" : "open");
		say(line);
		lines++;
	}
}

typedef struct { uint64_t name; int to, is_at_once, tries, last; ULONGLONG next; } Move;
static Move moves[MOST_MOVES];
static int moves_count;
static char moves_heard[256];
static uint32_t moves_label;

static int thousandths(uint16_t half) {
	int size = (half >> 10) & 31, value = half & 1023;
	float it = size ? (1 + value / 1024.0f) * (float)(1 << size) / 32768.0f : value / 16777216.0f;
	it = it > 2 ? 2 : it;
	return (int)((half & 0x8000 ? -it : it) * 1000 + (half & 0x8000 ? -0.5f : 0.5f));
}

static int read_ajar(uint64_t name, int* at, int* to) {
	uint8_t* door = ((uint8_t* (*)(uint64_t))(base + FIND_DOOR))(name);
	uint16_t both[3];
	if (!door || !read_at(GetCurrentProcess(), door + DOOR_AJAR, both, sizeof both)) return 0;
	*at = thousandths(both[0]);
	*to = thousandths(both[2]);
	return 1;
}

static void hear_moves(const char* from) {
	unsigned long long name;
	int to, at, going, length;
	char line[160];
	if (strcmp(from, moves_heard)) {
		Move had[MOST_MOVES];
		int had_count = moves_count;
		memcpy(had, moves, sizeof had);
		moves_count = 0;
		for (const char* one = from; (one = strpbrk(one, "|,")) != NULL && moves_count < MOST_MOVES; one++) {
			if (strspn(one + 1, "0123456789abcdef") != 16 || sscanf(one + 1, "%16llx=%d%n", &name, &to, &length) != 2 || !name || to < -1000 || to > 1000) continue;
			Move new = { name, to, one[1 + length] == '!', 0, 9999, 0 };
			for (int i = 0; i < had_count; i++) if (had[i].name == name && had[i].to == to && had[i].is_at_once == new.is_at_once) new = had[i];
			moves[moves_count++] = new;
		}
		strcpy(moves_heard, from);
	}
	for (Move* one = moves; one < moves + moves_count; one++) {
		if (one->tries >= MOVE_TRIES || !read_ajar(one->name, &at, &going)) continue;
		if (abs(at - one->to) <= MOVED || (abs(one->to) == 1000 && abs(at) >= 1000 - MOVED)) { one->last = at; continue; }
		if (at != one->last && (one->tries || (abs(going - one->to) <= MOVED && !one->is_at_once))) { one->last = at; one->next = GetTickCount64() + MOVE_AGAIN; continue; }
		if (GetTickCount64() < one->next) continue;
		one->last = at;
		one->next = GetTickCount64() + MOVE_AGAIN;

		int turned = one->tries >= 4 && one->tries % 2 && abs(one->to) == 1000;
		float wide = (turned ? -one->to : one->to) / 1000.0f;
		uint64_t given[4] = { one->name, 0, 1, 0 };
		memcpy(&given[1], &wide, sizeof wide);
		struct { uint64_t* given; uint64_t unused; int count; uint8_t rest[108]; } call = { given, 0, 4, { 0 } };

		int is_driven = !one->is_at_once && one->tries < DRIVE_TRIES;
		((void (*)(void*))(base + (is_driven ? DRIVE_DOOR : MOVE_DOOR)))(&call);
		one->tries++;
		if (lines >= MOST_LINES) continue;
		snprintf(line, sizeof line, "door %016llx: at %d, going %d, %s to %d, try %d", (unsigned long long)one->name, at, going, is_driven ? "driven" : "put", (int)(wide * 1000), one->tries);
		say(line);
		lines++;
	}
}

static void tell_ajar(void) {
	static uint32_t number;
	char body[256] = "|", text[300];
	size_t end = 1;
	int at, to;
	char moved[256] = { 0 };
	if (moves_label) {
		void* key = base + TEXT_LOCK;
		((void (*)(void*))(base + LOCK))(key);
		uint8_t* words = find_words(moves_label - 1);
		if (words) read_text(words, moved);
		((void (*)(void*))(base + UNLOCK))(key);
	}
	hear_moves(memcmp(moved, MOVE_MARK, sizeof MOVE_MARK - 1) ? "" : moved);
	if (!ajar_label) return;
	for (int i = 0; i < doors_count; i++) {
		if (!read_ajar(doors[i].name, &at, &to)) continue;
		if (to != doors[i].going) {
			uint8_t* door = ((uint8_t* (*)(uint64_t))(base + FIND_DOOR))(doors[i].name);
			char line[120];
			uint8_t mode = 0;
			if (door) read_at(GetCurrentProcess(), door + DOOR_MODE, &mode, 1);
			snprintf(line, sizeof line, "door %016llx: at %d, going %d -> %d, mode %u", (unsigned long long)doors[i].name, at, doors[i].going, to, mode);
			if (lines++ < MOST_LINES) say(line);
			doors[i].going = to;
		}
		if ((abs(at) < MOVED && abs(to) < MOVED)) continue;
		char one[40];
		int length = snprintf(one, sizeof one, "%016llx=%d/%d,", (unsigned long long)doors[i].name, at, to);
		if (sizeof AJAR_MARK + 14 + end + (size_t)length > ajar_room) break;
		memcpy(body + end, one, (size_t)length + 1);
		end += (size_t)length;
	}
	number = (number + 1) % 1000000;
	int used = snprintf(text, sizeof text, AJAR_MARK "%06u%s|%06u", number, body, number);
	if (used > 0 && (size_t)used < ajar_room) memcpy(ajar_label, text, (size_t)used + 1);
}

static struct { uint32_t which; int is_changed; } traits[MOST_TRAITS];
static int traits_count;
static uint8_t* traits_of;
static uint32_t traits_number;
static struct { uint32_t which; int was; } watched_traits[MOST_TRAITS];
static volatile uint32_t own_number, free_areas[3];

#define MOST_BANS 24
static struct { uint32_t rules[3], which; } bans[MOST_BANS];
static int bans_count;
static SRWLOCK bans_lock = SRWLOCK_INIT;

static void tell_ban(const uint32_t* rules, const uint8_t* weapon, int is_free) {
	uint32_t which = 0;
	char line[120];
	int i = 0;
	if (weapon) read_at(GetCurrentProcess(), weapon + 0x20, &which, sizeof which);
	AcquireSRWLockExclusive(&bans_lock);
	while (i < bans_count && (memcmp(bans[i].rules, rules, 12) || bans[i].which != which)) i++;
	int is_new = i == bans_count && i < MOST_BANS;
	if (is_new) {
		memcpy(bans[i].rules, rules, 12);
		bans[i].which = which;
		bans_count++;
	}
	ReleaseSRWLockExclusive(&bans_lock);
	if (!is_new) return;
	snprintf(line, sizeof line, "own character: the area forbids %08x %08x %08x for %08x, %s", rules[0], rules[1], rules[2], which, is_free ? "not here" : "left so");
	say(line);
}

static uint8_t on_area(const void* at, uint32_t number, const uint32_t* rules, const uint8_t* weapon) {
	uint8_t is_forbidden = ((uint8_t (*)(const void*, uint32_t, const uint32_t*, const uint8_t*))(base + AREA_RULE))(at, number, rules, weapon);
	if (!is_forbidden || !is_on || !number || number != own_number) return is_forbidden;
	int is_free = !(rules[0] & ~free_areas[0]) && !(rules[1] & ~free_areas[1]) && !(rules[2] & ~free_areas[2]);
	tell_ban(rules, weapon, is_free);
	return !is_free;
}

static void on_enter(const uint8_t* character, const uint32_t* rules, const uint32_t* left) {
	uint32_t ours[4];
	if (is_on && own_number && character && *(const uint32_t*)(character + CHARACTER_NUMBER) == own_number && rules[PUT_AWAY >> 5] & free_areas[PUT_AWAY >> 5] & 1u << (PUT_AWAY & 31)) {
		memcpy(ours, rules, sizeof ours);
		ours[PUT_AWAY >> 5] &= ~(1u << (PUT_AWAY & 31));
		rules = ours;
		if (lines++ < MOST_LINES) say("own character: the weapon stays in hand on the way in");
	}
	((void (*)(const void*, const void*, const void*))(base + ENTER_AREA))(character, rules, left);
}

static volatile int wants_aim;
static int is_own(const uint8_t* character) {
	return is_on && wants_aim && character && own_number && *(const uint32_t*)(character + CHARACTER_NUMBER) == own_number;
}
static void tell_aim(int* was, int is, const char* what) {
	char line[100];
	if (*was == is) return;
	*was = is;
	if (lines++ >= MOST_LINES) return;
	snprintf(line, sizeof line, "own character: %s: %d%d%d", what, is & 1, is >> 1 & 1, is >> 2 & 1);
	say(line);
}
static int held_back;
static uint64_t on_aimed(uint8_t* aiming, void* from, void* to, void* rest) {
	uint64_t is = ((uint64_t (*)(void*, void*, void*, void*))(base + FIND_AIMED))(aiming, from, to, rest);
	if (!is_own(*(uint8_t**)(aiming + 8))) return is;
	held_back = (aiming[0x15F0] != 0) | (aiming[0x15F2] != 0) << 1;
	aiming[0x15F0] = aiming[0x15F2] = 0;
	return is;
}
static uint64_t on_held_back(uint8_t* aiming) {
	static int was;
	uint64_t is = ((uint64_t (*)(void*))(base + FIND_HELD_BACK))(aiming);
	if (!is_own(*(uint8_t**)(aiming + 8))) return is;
	tell_aim(&was, held_back | (aiming[0x15F3] != 0) << 2, "may not fire where it aims, not here");
	aiming[0x15F3] = 0;
	return is;
}
static uint8_t on_may_fire(uint8_t* character, uint32_t hand) {
	static int was;
	uint8_t is = ((uint8_t (*)(void*, uint32_t))(base + IS_HELD_BACK))(character, hand);
	if (!is_own(character)) return is;
	tell_aim(&was, is != 0, "may not fire at whom it aims, not here");
	return 0;
}

static void look_at_hands(void) {
	static int was = -1;
	uint32_t number = own_number;
	uint8_t signs = 0;
	char line[120];
	if (!number) return;
	uint8_t* hand = ((uint8_t* (*)(uint32_t))(base + HAND_SIGNS))(number);
	uint8_t* armed = ((uint8_t* (*)(uint32_t))(base + ARMED_SIGNS))(number);
	uint8_t* kept = ((uint8_t* (*)(uint32_t))(base + FIND_TRAITS))(number);
	int is = ((uint8_t (*)(uint32_t))(base + CAN_SWITCH))(number) != 0;
	if (hand && read_at(GetCurrentProcess(), hand + 0x48, &signs, 1) && signs & 0x20) is |= 2;
	if (armed && read_at(GetCurrentProcess(), armed + 0x234, &signs, 1) && signs & 0x40) is |= 4;
	if (kept && read_at(GetCurrentProcess(), kept + 0x28, &signs, 1) && signs & 0x20) is |= 8;
	if (kept && read_at(GetCurrentProcess(), kept + 0xB4, &signs, 1) && signs & 0x20) is |= 16;
	if (kept && read_at(GetCurrentProcess(), kept + 0x12, &signs, 1) && signs & 8) is |= 32;
	if (kept && read_at(GetCurrentProcess(), kept + 0x9E, &signs, 1) && signs & 8) is |= 64;
	if (is == was) return;
	was = is;
	if (lines++ >= MOST_LINES) return;
	snprintf(line, sizeof line, "own character: may change weapon %d; hand %d, armed %d, 197 %d %d, 19 %d %d", is & 1, is >> 1 & 1, is >> 2 & 1, is >> 3 & 1, is >> 4 & 1, is >> 5 & 1, is >> 6 & 1);
	say(line);
}

static int has_trait(const uint8_t* kept, uint32_t which) {
	return ((const uint32_t*)(kept + TRAITS_ASKED))[which >> 5] >> (which & 31) & 1;
}
static void set_trait(uint8_t* character, uint32_t which, int is_on_now) {
	void* key = base + TRAITS_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	((void (*)(void*, uint32_t, uint32_t))(base + SET_TRAIT))(character, which, is_on_now);
	((void (*)(void*))(base + UNLOCK))(key);
}
static volatile int wants_car;
static uint32_t car_number;

static int free_car(uint32_t number, int is_free) {
	uint8_t* kept = ((uint8_t* (*)(uint32_t))(base + CAR_SIGNS))(number);
	int is_changed = 0;
	if (!kept) return 0;
	void* key = base + TRAITS_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	uint32_t* signs = (uint32_t*)(kept + 0x10);
	if ((*signs >> CAR_FREE & 1) != (uint32_t)is_free) {
		*signs ^= 1u << CAR_FREE;
		is_changed = 1;
		if (*(uint64_t*)(kept + 0x20) | *(uint64_t*)(kept + 0x30)) (*(void (**)(void*, uint32_t))(kept + 0x38))(kept + 0x20, CAR_FREE);
	}
	((void (*)(void*))(base + UNLOCK))(key);
	return is_changed;
}

static void give_car_back(void) {
	if (car_number) free_car(car_number, 0);
	car_number = 0;
}

static void look_at_car(void) {
	static uint32_t was_areas, was_of;
	uint8_t* car = *(uint8_t* volatile*)(base + OWN_CAR);
	uint32_t number = 0, areas = 0;
	float limit = 0;
	char line[120];
	if (!wants_car) return;
	if (!car || !read_at(GetCurrentProcess(), car + CHARACTER_NUMBER, &number, sizeof number) || !number) { give_car_back(); return; }
	uint8_t* pace = ((uint8_t* (*)(uint32_t))(base + CAR_PACE))(number);
	if (!pace) { give_car_back(); return; }
	if (number != car_number) give_car_back();
	if (free_car(number, 1)) car_number = number;
	if (!read_at(GetCurrentProcess(), pace + 0x4BC, &areas, sizeof areas) || !read_at(GetCurrentProcess(), pace + 0x470, &limit, sizeof limit)) return;
	areas &= 0xFF;
	if (areas == was_areas && number == was_of) return;
	was_areas = areas;
	was_of = number;
	if (lines++ >= MOST_LINES) return;
	snprintf(line, sizeof line, "own car: %u areas with a speed limit, it is %.1f", areas, limit > 9999 ? -1 : limit);
	say(line);
}

static void hear_traits(const char* from) {
	uint32_t asked[MOST_TRAITS], number = 0, areas[3] = { 0 };
	wants_car = strstr(from, "|car") || strstr(from, ",car");
	if (!wants_car) give_car_back();
	wants_aim = strstr(from, "|aim") || strstr(from, ",aim");
	int count = 0, watched = 0;
	for (from = strpbrk(from, "|,"); from && count < MOST_TRAITS; from = strpbrk(from + 1, "|,")) {
		uint32_t which;
		if (from[1] == 'a' && sscanf(from + 2, "%2u", &which) == 1 && which < 96) areas[which >> 5] |= 1u << (which & 31);
		if (from[1] == '?' && sscanf(from + 2, "%4u", &which) == 1 && which < TRAITS && watched < MOST_TRAITS) watched_traits[watched++].which = which;
		if (sscanf(from + 1, "%4u", &which) == 1 && which < TRAITS) asked[count++] = which;
	}
	for (int i = 0; i < 3; i++) free_areas[i] = areas[i];
	if (!areas[0] && !areas[1] && !areas[2] && !wants_aim) own_number = 0;
	if (!count && !watched && !traits_count && !areas[0] && !areas[1] && !areas[2] && !wants_aim) return;
	uint8_t* character = *(uint8_t* volatile*)(base + OWN_CHARACTER);
	if (!character || !read_at(GetCurrentProcess(), character + CHARACTER_NUMBER, &number, sizeof number)) { traits_count = 0; own_number = 0; return; }
	own_number = number;
	const uint8_t* kept = ((uint8_t* (*)(uint32_t))(base + FIND_TRAITS))(number);
	if (character != traits_of || number != traits_number) traits_count = 0;
	traits_of = character;
	traits_number = number;
	char line[100];
	for (int i = 0; kept && i < watched; i++) {
		int is_now = has_trait(kept, watched_traits[i].which);
		if (is_now == watched_traits[i].was) continue;
		watched_traits[i].was = is_now;
		if (lines++ >= MOST_LINES) continue;
		snprintf(line, sizeof line, "own character: the game turned %u %s", watched_traits[i].which, is_now ? "on" : "off");
		say(line);
	}
	for (int i = 0; i < traits_count;) {
		int is_asked = 0;
		for (int k = 0; k < count; k++) is_asked |= asked[k] == traits[i].which;
		if (is_asked) { i++; continue; }
		if (traits[i].is_changed) set_trait(character, traits[i].which, 0);
		traits[i] = traits[--traits_count];
	}
	for (int k = 0; k < count; k++) {
		int i = 0;
		while (i < traits_count && traits[i].which != asked[k]) i++;
		int was = kept && has_trait(kept, asked[k]);
		if (i == traits_count) {
			traits[i].which = asked[k];
			traits[i].is_changed = !was;
			traits_count++;
		} else if (was) {
			continue;
		}
		if (was) continue;
		traits[i].is_changed = 1;
		set_trait(character, asked[k], 1);
		kept = ((uint8_t* (*)(uint32_t))(base + FIND_TRAITS))(number);
		if (lines++ >= MOST_LINES) continue;
		snprintf(line, sizeof line, "own character: %u is %s", asked[k], kept && has_trait(kept, asked[k]) ? "on" : "still off");
		say(line);
	}
}

static void find_labels(void) {
	char text[sizeof MORE_MARK];
	const char* had = label;
	const char* had_more = more_label;
	const char* had_mods = mods_label;
	const char* had_menu = menu_label;
	const char* had_words = words_label;
	const char* had_games = games_label;
	const char* had_ajar = ajar_label;
	HANDLE self = GetCurrentProcess();
	void* key = base + TEXT_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	int is_new = 0;
	uint32_t asks = 0, hides = 0, hides_more = 0, allows = 0, own = 0, moves_in = 0;
	static char open[LABELS * 256 + 1];
	size_t open_end = 0;
	for (uint32_t i = 0; i < LABELS; i++) {
		uint8_t* words = find_words(i);
		if (!words || !read_at(self, words, text, sizeof text)) continue;
		if (memcmp(text, PRESS_MARK, sizeof PRESS_MARK - 1) == 0) asks = i + 1;
		if (memcmp(text, HIDE_MARK, sizeof HIDE_MARK - 1) == 0) hides = i + 1;
		if (memcmp(text, HIDE_MORE_MARK, sizeof HIDE_MORE_MARK - 1) == 0) hides_more = i + 1;
		if (memcmp(text, ALLOW_MARK, sizeof ALLOW_MARK - 1) == 0) allows = i + 1;
		if (memcmp(text, TRAITS_MARK, sizeof TRAITS_MARK - 1) == 0) own = i + 1;
		if (memcmp(text, MOVE_MARK, sizeof MOVE_MARK - 1) == 0) moves_in = i + 1;
		if (memcmp(text, DOORS_MARK, sizeof DOORS_MARK - 1) == 0) {
			open_end += read_text(words, open + open_end);
		}
		int is_ours_too = is_new_label(text, MODS_MARK, sizeof MODS_MARK - 1, had_mods, words);
		int is_more = is_new_label(text, MORE_MARK, sizeof MORE_MARK - 1, had_more, words);
		int is_menu = is_new_label(text, MENU_MARK, sizeof MENU_MARK - 1, had_menu, words);
		int is_words = is_new_label(text, WORDS_MARK, sizeof WORDS_MARK - 1, had_words, words);
		int is_games = is_new_label(text, GAMES_MARK, sizeof GAMES_MARK - 1, had_games, words);
		int is_ajar = is_new_label(text, AJAR_MARK, sizeof AJAR_MARK - 1, had_ajar, words);
		if (!is_ours_too && !is_more && !is_menu && !is_words && !is_games && !is_ajar && !is_new_label(text, MARK, sizeof MARK - 1, had, words)) continue;
		size_t room = room_of(words);
		if (!room) continue;
		if (is_ours_too) { mods_room = room; mods_label = (char*)words; continue; }
		if (is_menu) { menu_room = room; menu_label = (char*)words; continue; }
		if (is_words) { words_room = room; words_label = (char*)words; continue; }
		if (is_games) { games_room = room; games_label = (char*)words; continue; }
		if (is_ajar) { ajar_room = room; ajar_label = (char*)words; continue; }
		if (is_more) { more_room = room; more_label = (char*)words; continue; }
		label_room = room;
		label = (char*)words;
		is_new = 1;
	}
	char list[512] = { 0 };
	const uint32_t both[2] = { hides, hides_more };
	for (size_t i = 0, end = 0; i < 2; i++) if (both[i]) end += read_text(find_words(both[i] - 1), list + end);
	char scripts[256] = { 0 };
	if (allows) read_text(find_words(allows - 1), scripts);
	char character[256] = { 0 };
	if (own) read_text(find_words(own - 1), character);
	moves_label = moves_in;
	((void (*)(void*))(base + UNLOCK))(key);
	open[open_end] = 0;
	hear_hidden(is_away() && !is_halted ? "" : list);
	allow_scripts(is_away() && !is_halted ? "" : scripts);
	hear_doors(is_away() && !is_halted ? "" : open);
	hear_traits(is_away() && !is_halted ? "" : character);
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
	if (!press_label) { is_halted = 0; return; }
	void* key = base + TEXT_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	uint8_t* words = find_words(press_label - 1);
	read_text(words, text);
	((void (*)(void*))(base + UNLOCK))(key);
	uint32_t number, ours, code;
	int got = sscanf(text, PRESS_MARK "%6u|%1u|", &number, &ours);
	if (got < 2) number = press_number, ours = 0;
	InterlockedExchange(&is_gone, got == 2 && strstr(text, GONE_MARK) != NULL);
	is_halted = got == 2 && !is_gone && number;
	if (is_gone || (got == 2 && !number)) quiet = QUIET_FOR;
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
		int on;
		uint8_t* flags;
		if (kind == 2 && !in_corner) {
			if (!is_repeated(about)) return 0;
			if (find_command(command_of(about), &on, &flags)) kind = 5;
		}
		if (kind == 3 && !find_command(command_of(about), &on, &flags)) kind = 2;
		if (kind == 1) ms = *(uint32_t*)(press + HOLD_MS);
	}
	memcpy(one->at, at, sizeof one->at);
	char buttons[5];
	buttons_of(about, buttons);
	if (in_corner && (buttons[1] || two_ways(about))) kind = 2;
	one->button = buttons[0];
	memcpy(one->more, in_corner ? buttons + 1 : "\0\0\0", 4);
	one->kind = kind;
	one->ms = ms > 60000 ? 0 : ms;
	one->has_place = 1;
	one->in_corner = in_corner;
	read_words(about + PROMPT_WORDS, words, in_corner);
	Lens* lens = in_corner || !*(uint32_t*)(about + PROMPT_ICON) ? NULL : find_lens(one->blip, at);
	if (lens) {
		char own[WITH_SIGNS];
		strcpy(own, words[0] == '#' && words[1] == '2' ? words + (words[2] ? 3 : 2) : words);
		snprintf(words, WITH_SIGNS, own[0] ? "#1 %s" : "#1", own);
		lens->is_beside = 1;
	}
	*usable = about[PROMPT_FLAGS] & 1;
	*alpha = *(float*)(about + PROMPT_ALPHA);
	return 1;
}

static size_t describe(Prompt* one, char* into, size_t room) {
	char words[WITH_SIGNS + 3] = { 0 };
	int usable = 1;
	float alpha = 1;
	if (!look_at(one, &usable, &alpha, words) && !(one->full && one->has_place)) return 0;
	char place[40] = "-";
	if (one->where == IN_FOCUS) place[0] = '=';
	if (!one->in_corner) snprintf(place, sizeof place, "%ld,%ld,%ld", whole(1000 * one->at[0]), whole(1000 * one->at[1]), whole(1000 * one->at[2]));
	int wrote = snprintf(into, room, "|%08x,%s,%d%.1s%.3s,%u,%ld,%d,%ld%s%s", one->code, place, one->kind, one->button ? &one->button : "", one->more, one->ms, one->full ? 1000 : whole(one->progress * 1000), usable, whole(alpha * 100), words[0] ? "," : "", words);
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

typedef struct { int order, next, which; } Listed;
static int add_listed(Listed* listed, int count, int order, int next, int which) {
	int at = count;
	while (at && (listed[at - 1].order < order || (listed[at - 1].order == order && listed[at - 1].next < next))) { listed[at] = listed[at - 1]; at--; }
	listed[at] = (Listed){ order, next, which };
	return count + 1;
}

static int is_side_by_side(void) {
	HANDLE self = GetCurrentProcess();
	uint8_t *screen, *asks;
	uint16_t asked;
	uint32_t way;
	return read_at(self, base + HINTS, &screen, 8) && screen && read_at(self, screen + HINTS_ASKED, &asked, 2) && asked && read_at(self, screen + HINTS_ASKS, &asks, 8)
		&& read_at(self, asks + 8 * (size_t)asked - 4, &way, 4) && way == SIDE_BY_SIDE;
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
		if (is_shown && one->code == CLOSE_LOOK) close |= BY_MOVE;
		if (is_shown != one->was_shown && changes < MOST_TOLD) {
			one->was_shown = is_shown;
			changed[changes++] = *one;
			one->furthest = 0;
		}
	}
	Row now_rows[MOST_ROWS];
	char now_name[sizeof name_words];
	memcpy(now_name, name_words, sizeof now_name);
	int rows_now = rows_count;
	memcpy(now_rows, rows, sizeof rows);
	ReleaseSRWLockExclusive(&lock);
	for (int i = 0; i < rows_now; i++) if (now_rows[i].button == SCROLLS) close |= BY_WHEEL;
	look_close(close);
	told = told % 999999 + 1;
	pages[0].room = label_room - 8;
	pages[0].used = (size_t)snprintf(pages[0].text, sizeof pages[0].text, MARK "%06u|" VERSION, told);
	pages[1].room = more_label ? more_room - 8 : 0;
	pages[1].used = (size_t)snprintf(pages[1].text, sizeof pages[1].text, MORE_MARK "%06u", told);
	if (count + rows_now && is_side_by_side()) add_entry(pages, "|across", 7);

	Listed listed[MOST_TOLD + MOST_ROWS];
	int in_list = 0;
	for (int i = 0; i < count; i++) {
		if (now_shown[i].in_list) in_list = add_listed(listed, in_list, now_shown[i].where == IN_FOCUS ? INT_MIN : now_shown[i].order, now_shown[i].next, i);
		else is_told[i] = add_entry(pages, entry, describe(&now_shown[i], entry, sizeof entry));
	}
	for (int i = 0; i < rows_now; i++) in_list = add_listed(listed, in_list, now_rows[i].order, now_rows[i].next, MOST_TOLD + i);
	size_t first_room = pages[0].room, second_used = pages[1].used;
	for (int n = 0; n < in_list; n++) {
		int i = listed[n].which;
		if (pages[1].used != second_used) pages[0].room = 0;
		if (i < MOST_TOLD) {
			is_told[i] = add_entry(pages, entry, describe(&now_shown[i], entry, sizeof entry));
			continue;
		}

		i -= MOST_TOLD;
		Row* one = &now_rows[i];
		uint32_t same = 0;
		for (int k = 0; k < i; k++) same += now_rows[k].command == one->command;
		size_t length = (size_t)snprintf(entry, sizeof entry, "|%08x,-,4%.1s,0,0,1,100%s%s", ROW_CODE | same << 16 | one->command, one->button ? &one->button : "", one->words[0] ? "," : "", one->words);
		add_entry(pages, entry, length);
	}

	if (now_name[0]) {
		static char last_name[sizeof name_words];
		if (strcmp(now_name, last_name) && lines < MOST_LINES) {
			snprintf(line, sizeof line, "the name of the focus is [%s]", now_name);
			say(line);
			lines++;
		}
		strcpy(last_name, now_name);
		if (pages[1].used != second_used) pages[0].room = 0;
		add_entry(pages, entry, (size_t)snprintf(entry, sizeof entry, "|%08x,=,6,0,-1000,1,100,%s", NAME_CODE, now_name));
	}
	pages[0].room = first_room;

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
		memcpy(one->more, now_shown[i].more, sizeof one->more);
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
		snprintf(text, sizeof text, "row %d of %d [%s] command %u, button %.1s (%x), odd %08x", i + 1, count, now_there[i].words, now_there[i].command, now_there[i].button ? &now_there[i].button : "-", now_there[i].from, now_there[i].odd);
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
	strip_words(all, (int)strlen(all), into, 0);
	if (into[0]) add_sign(all, into);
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
	char text[300], entry[WITH_SIGNS + 16], line[200];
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
	say(is_halted ? "the resource is halted: only what it hides stays" : "the resource is gone: off, all is the game's");
	AcquireSRWLockExclusive(&lock);
	is_ours = 0;
	for (int i = 0; i < MOST_HELD; i++) held[i].on = 0;
	for (int i = 0; i < MOST_PROMPTS; i++) prompts[i].is_told = 0;
	rows_count = next_count = rows_changed = 0;
	name_words[0] = next_name[0] = 0;
	ReleaseSRWLockExclusive(&lock);
	if (!is_halted) { hear_hidden(""); give_back(); allow_scripts(""); hear_doors(""); hear_moves(""); hear_traits(""); }
	give_menu_back();
	menu_was_open = choices_count = 0;
	look_at_lenses(0);
	look_close(0);
}

#define PART_WORDS 0x1B0
#define MOST_IN_PART 32
#define DEEPEST 6
#define WORDS_EVERY 100

static int is_text(const char* words) {
	int length = 0;
	while (words[length]) if ((uint8_t)words[length++] < ' ') return 0;
	return length > 0 && MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, words, -1, NULL, 0) > 0;
}

static void add_words(const uint8_t* part, char* row, size_t size, int deep) {
	uint8_t about[PART_WORDS + 8], *in[MOST_IN_PART];
	if (!read_at(GetCurrentProcess(), part, about, sizeof about) || !about[PART_WANTED]) return;
	uint32_t many = *(uint32_t*)(about + PART_COUNT);
	if (!many) {
		char from[MOST_WORDS + 1] = { 0 }, words[MOST_WORDS + 2];
		uint8_t* at = *(uint8_t**)(about + PART_WORDS);
		if ((uintptr_t)at < 0x10000 || !read_at(GetCurrentProcess(), at, from, MOST_WORDS) || !is_text(from)) return;
		strip_words(from, MOST_WORDS, words, 0);
		for (char* letter = words; *letter; letter++) if (*letter == '=') *letter = ' ';
		size_t used = strlen(row);
		if (words[0] && used + strlen(words) + 2 < size) snprintf(row + used, size - used, "%s%s", !used ? "" : strchr(row, '=') ? " " : "=", words);
		return;
	}
	if (deep == DEEPEST || !about[PART_SEEN]) return;
	if (many > MOST_IN_PART) many = MOST_IN_PART;
	if (!read_at(GetCurrentProcess(), *(uint8_t**)(about + PART_PARTS), in, many * sizeof *in)) return;
	for (uint32_t i = 0; i < many; i++) if (in[i]) add_words(in[i], row, size, deep + 1);
}

static void read_spoken(char* text, size_t size) {
	uint8_t about[PART_PARTS + 8], *in[MOST_IN_PART];
	AcquireSRWLockShared(&hidden_lock);
	uint8_t* part = spoken.part;
	void* type = spoken.type;
	uint32_t name = spoken.name;
	ReleaseSRWLockShared(&hidden_lock);
	strcpy_s(text, size, "|");
	if (!part || !read_at(GetCurrentProcess(), part, about, sizeof about)) return;
	if (*(void**)about != type || *(uint32_t*)(about + PART_NAME) != name || !about[PART_WANTED] || !about[PART_SEEN]) return;
	uint32_t many = *(uint32_t*)(about + PART_COUNT);
	if (!many) return;
	if (many > MOST_IN_PART) many = MOST_IN_PART;
	if (!read_at(GetCurrentProcess(), *(uint8_t**)(about + PART_PARTS), in, many * sizeof *in)) return;
	for (uint32_t i = 0; i < many; i++) {
		char row[2 * MOST_WORDS] = { 0 };
		if (in[i]) add_words(in[i], row, sizeof row, 0);
		size_t used = strlen(text);
		if (row[0] && used + strlen(row) + 2 < size) snprintf(text + used, size - used, "%s|", row);
	}
}

#define MOST_DRAWINGS 32
static int find_drawings(const uint8_t* part, uint8_t** into, int count, int deep) {
	uint8_t about[PART_PARTS + 8], *in[MOST_IN_PART];
	if (!read_at(GetCurrentProcess(), part, about, sizeof about) || !about[PART_SEEN]) return count;
	int is_box = !deep;
	for (int i = 0; i < 3; i++) is_box |= *(uint8_t**)about == base + BOX_KINDS[i];
	if (!is_box) {
		if (count < MOST_DRAWINGS) into[count++] = (uint8_t*)part;
		return count;
	}
	uint32_t many = *(uint32_t*)(about + PART_COUNT);
	if (!many || deep > DEEPEST) return count;
	if (many > MOST_IN_PART) many = MOST_IN_PART;
	if (!read_at(GetCurrentProcess(), *(uint8_t**)(about + PART_PARTS), in, many * sizeof *in)) return count;
	for (uint32_t i = 0; i < many; i++) if (in[i]) count = find_drawings(in[i], into, count, deep + 1);
	return count;
}

static void hide_drawings(void) {
	uint8_t about[PART_PARTS + 8], around[PART_NAME + 4], *found[MOST_DRAWINGS];
	int count = 0;
	AcquireSRWLockExclusive(&hidden_lock);
	if (spoken.part && read_at(GetCurrentProcess(), spoken.part, about, sizeof about) && *(void**)about == spoken.type && *(uint32_t*)(about + PART_NAME) == spoken.name
		&& read_at(GetCurrentProcess(), *(uint8_t**)(about + PART_PARENT), around, sizeof around)) {
		Hidden as = { *(uint32_t*)(around + PART_NAME), spoken.name, '+' };
		if (is_hidden(&as)) count = find_drawings(spoken.part, found, 0, 0);
		for (int i = 0; i < count; i++) touch(found[i], &as, 1);
	}
	ReleaseSRWLockExclusive(&hidden_lock);
	for (int i = 0; i < count; i++) set_seen(found[i], 0);
}

static void tell_spoken(void) {
	static char body[200] = "|";
	static ULONGLONG next;
	char text[256];
	if (!words_label) return;
	hide_drawings();
	if (GetTickCount64() >= next) {
		next = GetTickCount64() + WORDS_EVERY;
		read_spoken(body, sizeof body);
	}
	int used = snprintf(text, sizeof text, WORDS_MARK "%06u%s%06u", told, body, told);
	if (used > 0 && (size_t)used < words_room) memcpy(words_label, text, (size_t)used + 1);
}

#define RING 0xe4ab8057
#define RING_AT 0x120
#define RING_NUMBERS 0xB8
#define NUMBER_AT 0x30
#define MOST_NUMBERS 20
static const uint8_t TOLD[] = { 0, 1, 2, 3, 4, 5, 6, 7, 10, 11, 12, 13, 14, 15, 16, 17, 18 };
#define WHOLE_NUMBERS (1u << 0 | 1u << 1 | 1u << 2 | 1u << 5 | 1u << 6 | 1u << 10 | 1u << 18)

static int is_fair(float number) { return number > -1e5f && number < 1e5f; }

static uint8_t* read_ring(const uint8_t* about, float* at, char* text, size_t size) {
	uint8_t inside[RING_AT + 0x40], *in[MOST_IN_PART], *numbers[MOST_NUMBERS];
	uint32_t many = *(uint32_t*)(about + PART_COUNT);
	uint8_t* found = NULL;
	if (many > MOST_IN_PART) many = MOST_IN_PART;
	if (!many || !read_at(GetCurrentProcess(), *(uint8_t**)(about + PART_PARTS), in, many * sizeof *in)) return NULL;
	for (uint32_t i = 0; i < many && !found; i++) {
		if (in[i] && read_at(GetCurrentProcess(), in[i], inside, sizeof inside) && *(uint32_t*)(inside + PART_NAME) == RING) found = in[i];
	}
	if (!found || !read_at(GetCurrentProcess(), *(uint8_t**)(inside + RING_NUMBERS), numbers, sizeof numbers)) return NULL;
	memcpy(at, inside + RING_AT, 2 * sizeof *at);
	if (!is_fair(at[0]) || !is_fair(at[1])) return NULL;
	size_t used = 0;
	for (int i = 0; i < (int)sizeof TOLD; i++) {
		union { uint32_t whole; float part; } number;
		if (!numbers[TOLD[i]] || !read_at(GetCurrentProcess(), numbers[TOLD[i]] + NUMBER_AT, &number, sizeof number)) return NULL;
		int is_whole = WHOLE_NUMBERS >> TOLD[i] & 1;
		if (is_whole ? number.whole > 0xffff : !is_fair(number.part)) return NULL;
		int added = is_whole ? snprintf(text + used, size - used, ",%u", number.whole) : snprintf(text + used, size - used, ",%.3g", number.part);
		if (added < 0 || (size_t)added >= size - used) return NULL;
		used += (size_t)added;
	}
	return found;
}

static void tell_games(void) {
	static int were;
	uint8_t* drawn[MOST_GAMES];
	char body[256] = "|", text[256], said[MOST_GAMES][160];
	uint32_t names[MOST_GAMES];
	float at[MOST_GAMES][2], first[2] = { 0 }, now[2] = { 0 };
	int count = 0;
	if (!games_label) return;
	AcquireSRWLockExclusive(&hidden_lock);
	for (int i = 0; i < MOST_RINGED && count < MOST_GAMES; i++) {
		uint8_t about[PART_PARTS + 8], around[RING_AT + 8];
		Hidden as = { ringed[i].around, ringed[i].name, '*' };
		if (!ringed[i].part || !is_hidden(&as)) continue;
		if (!read_at(GetCurrentProcess(), ringed[i].part, about, sizeof about) || *(void**)about != ringed[i].type || *(uint32_t*)(about + PART_NAME) != ringed[i].name) { ringed[i].part = NULL; continue; }
		if (!about[PART_WANTED] || !about[PART_SEEN] || !(drawn[count] = read_ring(about, at[count], said[count], sizeof said[count]))) continue;

		if (!read_at(GetCurrentProcess(), *(uint8_t**)(about + PART_PARENT), around, sizeof around)) continue;
		memcpy(now, around + RING_AT, sizeof now);
		if (!is_fair(now[0]) || !is_fair(now[1])) continue;
		if (!count || at[count][0] < first[0]) memcpy(first, at[count], sizeof first);
		names[count] = ringed[i].name;
		touch(drawn[count++], &as, 1);
	}
	ReleaseSRWLockExclusive(&hidden_lock);
	for (int i = 0; i < count; i++) if (drawn[i][PART_SEEN]) set_seen(drawn[i], 0);
	for (int i = 0; i < count; i++) {
		size_t length = strlen(body);
		snprintf(body + length, sizeof body - length, "%08x,%.0f,%.0f%s|", names[i], now[0] + at[i][0] - first[0], now[1] + at[i][1] - first[1], said[i]);
	}
	if (!count && !were) return;
	were = count;
	static uint32_t games_told;
	games_told = (games_told + 1) % 1000000;
	int used = snprintf(text, sizeof text, GAMES_MARK "%06u%s%06u", games_told, body, games_told);
	if (used > 0 && (size_t)used < games_room) memcpy(games_label, text, (size_t)used + 1);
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
		static int was_halted;

		if (InterlockedExchange(&is_on, 0) || (was_halted && !is_halted)) turn_off();
		was_halted = is_halted;
		return;
	}
	if (!InterlockedExchange(&is_on, 1)) say("the resource is there: on");
	look_at_lenses(1);
	if (label) tell();
	tell_menu();
	tell_spoken();
	tell_games();
	tell_rows();
	static ULONGLONG next_ajar;
	if (now >= next_ajar) {
		next_ajar = now + AJAR_EACH;
		tell_ajar();
		look_at_car();
		look_at_hands();
	}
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
	allow_scripts("");
	hear_doors("");
	hear_traits("");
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
	if (words_label) {
		memset(words_label + sizeof WORDS_MARK - 1, ' ', words_room - (sizeof WORDS_MARK - 1));
		words_label = NULL;
	}
	if (games_label) {
		memset(games_label + sizeof GAMES_MARK - 1, ' ', games_room - (sizeof GAMES_MARK - 1));
		games_label = NULL;
	}
	if (ajar_label) {
		memset(ajar_label + sizeof AJAR_MARK - 1, ' ', ajar_room - (sizeof AJAR_MARK - 1));
		ajar_label = NULL;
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
	write_jump(got + 0x40 * ON_AREA, on_area);
	write_jump(got + 0x40 * ON_AIMED, on_aimed);
	write_jump(got + 0x40 * ON_HELD_BACK, on_held_back);
	write_jump(got + 0x40 * ON_MAY_FIRE, on_may_fire);
	write_jump(got + 0x40 * ON_ENTER, on_enter);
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
	rows_count = next_count = 0;
	next_look = 0;
	press_label = 0;
	press_heard = 0;
	hidden_count = touched_count = 0;
	free(doors);
	doors = NULL;
	doors_count = 0;
	doors_heard[0] = 0;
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
