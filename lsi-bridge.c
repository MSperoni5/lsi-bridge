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

#define VERSION "1.0.0"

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
#define FIND_POINT 0x4FA06B0u
#define FIND_TEXT 0x37580D0u
#define LOCK 0x4B40u
#define UNLOCK 0x4D9DAB0u
#define TEXT_LOCK 0xAB444B8u
#define HOLD_KIND 0x61A50E0u
#define HOLD_KIND_2 0x61A51A0u

enum { ON_ACTION, ON_WORLD, ON_LIST, ON_OLD_LIST, ON_MAKE, ON_FOCUS_LIST, ON_FOCUS_WORLD, ON_FOCUS_MAKE, ON_END, ON_TAP, ON_HOLD, CALLS };
static const uint32_t CALL_AT[CALLS] = { 0x504791, 0x6FC1A1, 0x6FC1BF, 0x6FB31E, 0x6FC214, 0x6FBEE0, 0x6FBECC, 0x6FBF33, 0x6FAE80, 0x42CE23, 0x42CE64 };
static const uint32_t CALL_TO[CALLS] = { APPLY_PROMPT, DRAW_IN_WORLD, DRAW_IN_LIST, DRAW_IN_LIST, MAKE_IN_WORLD, DRAW_IN_LIST, DRAW_FOCUS_WORLD, MAKE_FOCUS_WORLD, DRAW_FOCUS, RUN_PRESS, RUN_PRESS };

#define ACTION_CODE 0x24
#define WANT_VISIBLE 0xAF
#define PROMPT_SIZE 0xD00
#define PROMPT_ATTACHED 0x60
#define ATTACHED_SIZE 0x60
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
#define PRESS_DONE 0x11
#define PRESS_PROGRESS 0x14
#define DONE 2
#define HOLD_MS 0x38
#define HOLD_SIZE 0x58
#define DRAWN_ID 0
#define DRAWN_PROGRESS 0x10

#define MOST_HIDDEN 63
#define MOST_PROMPTS 64
#define MOST_TOLD 8
#define MOST_WORDS 48
#define MOST_READ 400
#define ONE_TOLD 64
#define MOST_SEEN 1024
#define MOST_LINES 400
#define FULL 0.995f
#define FULL_FOR 3
#define OLD 1000

#define MARK "lsi_prompts "

#define PRESS_MARK "lsi_press "

#define MODS_MARK "lsi_mods "
#define MOST_MODS 32
#define MOD_NAME 40
#define MODS_EVERY 250
#define LOOK_EVERY 5000
#define PRESS_FOR 1000
#define PRESS_NEAR 0.1f
#define TRAIL 32
#define FIRST_LABEL 0x53584D01u
#define LABELS 256

#define PAUSE 0xf64c9087u

static const uint32_t FIRST_LIST[] = {
	0x7f7b4b54, 0x8c955209, 0xc1e6d780,
	0x41753e2e,
	0x2a05fb7d,
	0x60b5178f,
	0xd80e8bc8,
};

typedef struct {
	uint8_t* prompt;
	uint64_t id;
	uint32_t code;
	int drawn;
	int shown, was_shown;
	int where;
	int in_world;
	int loose;
	float progress, furthest;
	int full;
	float at[3];
	int kind;
	uint32_t ms;
	int has_place;
	long trail[TRAIL][3];
	uint32_t trail_count;
	ULONGLONG refreshed;
} Prompt;

enum { IN_WORLD, IN_LIST, IN_FOCUS };
static const char* const WHERE[] = { "in the world", "in the list", "as the focus" };

static const Host* host;
static uint8_t* base;
static uint8_t* page;
static int32_t old_target[CALLS], new_target[CALLS];

static SRWLOCK lock = SRWLOCK_INIT;
static uint32_t hidden[MOST_HIDDEN];
static int hidden_count;
static int every;
static Prompt prompts[MOST_PROMPTS];
static uint32_t fresh[64];
static int fresh_count;
static char* label;
static size_t label_room;
static char* mods_label;
static size_t mods_room;
typedef struct { HMODULE module; int started; char name[MOD_NAME * 3 + 1]; char hash[65]; } Mod;
static Mod mods[MOST_MODS];
static int mods_count;
static volatile LONG watch;
static uint32_t mods_told;
static ULONGLONG next_mod;
static uint32_t press_label;
static uint32_t press_number;
static int press_heard;
static int is_ours;
static struct { int on; uint32_t code; float at[3]; ULONGLONG until; uint8_t* prompt; } asked;
static uint32_t done_code;
static int has_done;
static uint32_t told;
static int lines;
static uint32_t seen[MOST_SEEN];
static int seen_count;
static wchar_t list_path[MAX_PATH];
static wchar_t host_folder[MAX_PATH];
static SRWLOCK mods_lock = SRWLOCK_INIT;
static SRWLOCK looking = SRWLOCK_INIT;
static FILETIME list_time;
static int list_state = -1;
static ULONGLONG next_look;

static void say(const char* text) { host->log(NAME, text); }

static int is_hidden(uint32_t code) {
	for (int i = 0; i < hidden_count; i++)
		if (hidden[i] == code) return 1;
	return 0;
}

static int press_kind(const uint8_t* prompt) {
	uint8_t* hold = *(uint8_t**)(prompt + PROMPT_HOLD);
	if (!hold) return *(uint32_t*)(prompt + PROMPT_WAY) == 2 ? 2 : 0;
	uint8_t* type = *(uint8_t**)hold;
	return type == base + HOLD_KIND || type == base + HOLD_KIND_2 ? 1 : 2;
}

static int is_taken(const Prompt* one) {
	return is_hidden(one->code) || (every && one->in_world && one->code != PAUSE);
}

static void set_hidden(const uint32_t* codes, int count, int all) {
	char text[96];
	AcquireSRWLockExclusive(&lock);
	memcpy(hidden, codes, count * sizeof *codes);
	hidden_count = count;
	every = all;
	ReleaseSRWLockExclusive(&lock);
	snprintf(text, sizeof text, all ? "taking the prompts of %d actions, and all those in the world" : "taking the prompts of %d actions", count);
	say(text);
}

static int read_codes(char* text, uint32_t* codes) {
	int count = 0;
	for (char* line = strtok(text, "\r\n"); line && count < MOST_HIDDEN; line = strtok(NULL, "\r\n")) {
		char* end;
		unsigned long code = strtoul(line, &end, 16);
		if (end - line == 8 && code) codes[count++] = (uint32_t)code;
	}
	return count;
}

static void look_at_list(void) {
	WIN32_FILE_ATTRIBUTE_DATA about;
	if (!list_path[0] || !GetFileAttributesExW(list_path, GetFileExInfoStandard, &about)) {
		if (list_state != 0) set_hidden(FIRST_LIST, sizeof FIRST_LIST / sizeof *FIRST_LIST, 1);
		list_state = 0;
		return;
	}
	if (list_state == 1 && CompareFileTime(&about.ftLastWriteTime, &list_time) == 0) return;
	HANDLE file = CreateFileW(list_path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
	if (file == INVALID_HANDLE_VALUE) return;
	static char text[8192];
	DWORD got = 0;
	BOOL ok = ReadFile(file, text, sizeof text - 1, &got, NULL);
	CloseHandle(file);
	if (!ok) return;
	text[got] = 0;
	uint32_t codes[MOST_HIDDEN];
	int count = read_codes(text, codes);
	list_time = about.ftLastWriteTime;
	list_state = 1;
	set_hidden(codes, count, 0);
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
		if (!read_at(process, at + CALL_AT[i], call, 5) || call[0] != 0xe8 || memcmp(call + 1, &to, 4) != 0) return 0;
	}
	return 1;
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

static int is_asked(const Prompt* one) {
	if (asked.prompt == one->prompt) return 1;

	const Prompt* meant = asked.prompt ? find_prompt(asked.prompt) : NULL;
	if (meant && meant->code == asked.code && meant->shown) return 0;
	return one->has_place && fabsf(one->at[0] - asked.at[0]) < PRESS_NEAR && fabsf(one->at[1] - asked.at[1]) < PRESS_NEAR && fabsf(one->at[2] - asked.at[2]) < PRESS_NEAR;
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
	if (wanted || find_prompt(prompt)) remember(prompt, code);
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
	if (prompt && in_world && shown && every && (!one || one->code != *(uint32_t*)(prompt + PROMPT_CODE))) {
		one = remember(prompt, *(uint32_t*)(prompt + PROMPT_CODE));
		one->loose = 1;
	}
	if (one && in_world) one->in_world = 1;
	int ours = one && is_taken(one) && press_kind(prompt) != 2;
	if (one && drawn) {
		one->id = *(uint64_t*)(drawn + DRAWN_ID);
		one->drawn = shown;
		one->where = where;
		one->progress = *(float*)(drawn + DRAWN_PROGRESS);
		if (one->progress > one->furthest) one->furthest = one->progress;
		if (one->progress >= FULL) one->full = FULL_FOR;
	}
	ReleaseSRWLockExclusive(&lock);
	return ours;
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

static uint8_t* stands_for(uint8_t* focus) { return *(uint8_t**)(focus + FOCUS_PROMPT); }

static void on_focus_list(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* focus) {
	if (take(stands_for(focus), drawn, shown, IN_FOCUS, 0)) return;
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

static uint32_t press(uint8_t* what, void* moment, uint8_t* prompt, int is_tap) {
	uint32_t code = *(uint32_t*)(prompt + PROMPT_CODE);
	int ours = 0, done = 0;
	AcquireSRWLockExclusive(&lock);
	Prompt* one = find_prompt(prompt);
	ours = is_ours && one && one->code == code && is_taken(one) && press_kind(prompt) != 2;

	if (ours && asked.on && asked.code == code && !(is_tap && *(void**)(prompt + PROMPT_HOLD))) {
		if (GetTickCount64() > asked.until) asked.on = 0;
		else if (is_asked(one)) {
			done = 1;
			asked.on = 0;
			done_code = code;
			has_done = 1;
		}
	}
	ReleaseSRWLockExclusive(&lock);
	if (!ours) return ((uint32_t (*)(void*, void*))(base + RUN_PRESS))(what, moment);
	what[PRESS_DONE] = (uint8_t)done;
	*(float*)(what + PRESS_PROGRESS) = 0;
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

static void on_old_list(void* screen, uint8_t shown, uint8_t* drawn, uint8_t remove, uint8_t* unused) {
	(void)unused;
	uint64_t id = *(uint64_t*)(drawn + DRAWN_ID);
	AcquireSRWLockExclusive(&lock);
	int ours = 0;
	for (int i = 0; i < MOST_PROMPTS && !ours; i++) ours = prompts[i].prompt && prompts[i].id == id && id && is_taken(&prompts[i]);
	ReleaseSRWLockExclusive(&lock);
	if (ours) return;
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

static void find_labels(void) {
	char text[sizeof MARK];
	const char* had = label;
	const char* had_mods = mods_label;
	HANDLE self = GetCurrentProcess();
	void* key = base + TEXT_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	int is_new = 0;
	uint32_t asks = 0;
	for (uint32_t i = 0; i < LABELS; i++) {
		uint8_t* words = find_words(i);
		if (!words || !read_at(self, words, text, sizeof MARK)) continue;
		if (memcmp(text, PRESS_MARK, sizeof PRESS_MARK - 1) == 0) asks = i + 1;
		int is_ours_too = is_new_label(text, MODS_MARK, sizeof MODS_MARK - 1, had_mods, words);
		if (!is_ours_too && !is_new_label(text, MARK, sizeof MARK - 1, had, words)) continue;
		size_t room = room_of(words);
		if (!room) continue;
		if (is_ours_too) { mods_room = room; mods_label = (char*)words; continue; }
		label_room = room;
		label = (char*)words;
		is_new = 1;
	}
	((void (*)(void*))(base + UNLOCK))(key);
	if (asks != press_label) { press_label = asks; press_heard = 0; }
	if (is_new) say("the resource's label was found: telling it what the game shows");
}

static void hear(void) {
	char text[96] = { 0 };
	if (!press_label) return;
	void* key = base + TEXT_LOCK;
	((void (*)(void*))(base + LOCK))(key);
	uint8_t* words = find_words(press_label - 1);
	for (size_t i = 0; words && i < sizeof text - 1 && read_at(GetCurrentProcess(), words + i, text + i, 1) && text[i]; i++);
	((void (*)(void*))(base + UNLOCK))(key);
	uint32_t number, ours, code = 0;
	long x = 0, y = 0, z = 0;
	int got = sscanf(text, PRESS_MARK "%6u|%1u|%8x,%ld,%ld,%ld", &number, &ours, &code, &x, &y, &z);
	if (got < 2) number = press_number, ours = 0;
	int changed, done;
	AcquireSRWLockExclusive(&lock);
	changed = (int)ours != is_ours;
	is_ours = (int)ours;
	if (press_heard && got == 6 && number != press_number) {
		asked.on = 1;
		asked.code = code;
		asked.at[0] = x / 1000.0f; asked.at[1] = y / 1000.0f; asked.at[2] = z / 1000.0f;
		asked.until = GetTickCount64() + PRESS_FOR;
		asked.prompt = find_told(code, (long[]){ x, y, z });
	}
	press_number = number;
	press_heard = 1;
	done = has_done;
	code = done_code;
	has_done = 0;
	ReleaseSRWLockExclusive(&lock);
	if (changed) say(ours ? "buttons are the resource's now" : "buttons are the game's again");
	if (done && lines < MOST_LINES) {
		snprintf(text, sizeof text, "%08x  done by the resource's press", code);
		say(text);
		lines++;
	}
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

static int look_at(Prompt* one, int* usable, float* alpha, char* words) {
	static uint8_t about[PROMPT_SIZE];
	HANDLE self = GetCurrentProcess();
	if (!read_at(self, one->prompt, about, sizeof about)) return 0;
	if (*(uint32_t*)(about + PROMPT_CODE) != one->code || !(about[PROMPT_STATE] & 1) || *(int*)(about + PROMPT_KEPT_OFF)) return 0;

	__declspec(align(32)) uint8_t attached[ATTACHED_SIZE + 0x20] = { 0 };
	__declspec(align(16)) float at[4] = { 0 };
	memcpy(attached, about + PROMPT_ATTACHED, ATTACHED_SIZE);
	if (!((uint8_t (*)(void*, float*))(base + FIND_POINT))(attached, at)) return 0;
	int kind = 0;
	uint32_t ms = 0;
	uint8_t* hold = *(uint8_t**)(about + PROMPT_HOLD);
	if (!hold && *(uint32_t*)(about + PROMPT_WAY) == 2) return 0;
	if (hold) {
		uint8_t press[HOLD_SIZE];
		if (!read_at(self, hold, press, sizeof press)) return 0;
		uint8_t* type = *(uint8_t**)press;
		if (type != base + HOLD_KIND && type != base + HOLD_KIND_2) return 0;
		kind = 1;
		ms = *(uint32_t*)(press + HOLD_MS);
	}
	memcpy(one->at, at, sizeof one->at);
	one->kind = kind;
	one->ms = ms > 60000 ? 0 : ms;
	one->has_place = 1;
	read_words(about + PROMPT_WORDS, words);
	*usable = about[PROMPT_FLAGS] & 1;
	*alpha = *(float*)(about + PROMPT_ALPHA);
	return 1;
}

static int describe(Prompt* one, char* into, size_t room, size_t kept) {
	char words[MOST_WORDS + 2] = { 0 };
	int usable = 1;
	float alpha = 1;
	if (!look_at(one, &usable, &alpha, words) && !(one->full && one->has_place)) return 0;
	int wrote = snprintf(into, room, "|%08x,%ld,%ld,%ld,%d,%u,%ld,%d,%ld", one->code, whole(1000 * one->at[0]), whole(1000 * one->at[1]), whole(1000 * one->at[2]), one->kind,
		one->ms, one->full ? 1000 : whole(one->progress * 1000), usable, whole(alpha * 100));
	if (wrote <= 0 || (size_t)wrote >= room) return 0;
	size_t length = strlen(words);
	if (length && wrote + 1 + length + kept < room) wrote += snprintf(into + wrote, room - wrote, ",%s", words);
	else if (length && (size_t)wrote + 1 < room) wrote += snprintf(into + wrote, room - wrote, ",");
	return wrote;
}

static void tell(void) {
	static char text[1024], line[200];
	Prompt now_shown[MOST_TOLD], changed[MOST_TOLD];
	int places[MOST_TOLD];
	int count = 0, changes = 0;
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
		if (is_shown != one->was_shown && changes < MOST_TOLD) {
			one->was_shown = is_shown;
			changed[changes++] = *one;
			one->furthest = 0;
		}
	}
	ReleaseSRWLockExclusive(&lock);
	told = told % 999999 + 1;
	size_t used = (size_t)snprintf(text, sizeof text, MARK "%06u|" VERSION, told);
	for (int i = 0; i < count; i++) used += describe(&now_shown[i], text + used, label_room - 8 - used, (size_t)(count - i - 1) * ONE_TOLD);

	AcquireSRWLockExclusive(&lock);
	for (int i = 0; i < count; i++) {
		Prompt* one = &prompts[places[i]];
		if (one->prompt != now_shown[i].prompt || one->code != now_shown[i].code) continue;
		memcpy(one->at, now_shown[i].at, sizeof one->at);
		one->kind = now_shown[i].kind;
		one->ms = now_shown[i].ms;
		one->has_place = now_shown[i].has_place;
		if (one->has_place) for (int k = 0; k < 3; k++) one->trail[one->trail_count % TRAIL][k] = whole(1000 * one->at[k]);
		if (one->has_place) one->trail_count++;
	}
	ReleaseSRWLockExclusive(&lock);
	for (int i = 0; i < changes && lines < MOST_LINES; i++, lines++) {
		char what[160];
		snprintf(what, sizeof what, "gone, held up to %ld%%", whole(changed[i].furthest * 100));
		if (changed[i].was_shown && !describe(&changed[i], what, sizeof what, 0)) strcpy(what, "shown, but it has no place");
		snprintf(line, sizeof line, "%08x %s %s", changed[i].code, changed[i].was_shown ? WHERE[changed[i].where] : "", what);
		say(line);
	}

	used += (size_t)snprintf(text + used, 8, "|%06u", told);
	memcpy(label, text, used + 1);
}

static void tell_new(void) {
	uint32_t codes[64];
	int ours[64];
	AcquireSRWLockExclusive(&lock);
	int count = fresh_count;
	for (int i = 0; i < count; i++) { codes[i] = fresh[i]; ours[i] = is_hidden(codes[i]); }
	fresh_count = 0;
	ReleaseSRWLockExclusive(&lock);
	for (int i = 0; i < count; i++) {
		char text[96];
		snprintf(text, sizeof text, "action %08x shows a prompt, ours: %s", codes[i], ours[i] ? "yes" : "no");
		say(text);
	}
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

static void tick(void* with) {
	(void)with;
	if (!page) return;
	tell_new();
	ULONGLONG now = GetTickCount64();
	if (now >= next_look) {
		next_look = now + 1000;
		look_at_list();
		find_labels();
	}
	hear();
	if (label) tell();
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

static int put_back(int count) {
	int all = 1;
	for (int i = 0; i < count; i++) all &= point_call_at(base + CALL_AT[i], new_target[i], old_target[i]);
	return all;
}

static void unload(void* with) {
	(void)with;
	if (!page) return;
	InterlockedIncrement(&watch);
	if (put_back(CALLS)) say("the game's calls are back as they were");
	else say("a call of the game was changed by someone else, left alone");
	AcquireSRWLockExclusive(&lock);
	is_ours = 0;
	asked.on = 0;
	ReleaseSRWLockExclusive(&lock);
	if (label) {

		memset(label + sizeof MARK - 1, ' ', label_room - (sizeof MARK - 1));
		label = NULL;
	}
	if (mods_label) {
		memset(mods_label + sizeof MODS_MARK - 1, ' ', mods_room - (sizeof MODS_MARK - 1));
		mods_label = NULL;
	}
	page = NULL;
}

static void find_list(void) {
	HMODULE owner;
	if (!GetModuleHandleExW(6, (LPCWSTR)host->log, &owner)) return;
	DWORD length = GetModuleFileNameW(owner, list_path, MAX_PATH);
	wchar_t* slash = length && length < MAX_PATH ? wcsrchr(list_path, L'\\') : NULL;
	if (!slash || slash + 1 + 16 > list_path + MAX_PATH) { list_path[0] = 0; return; }
	slash[1] = 0;
	wcscpy(host_folder, list_path);
	wcscpy(slash + 1, L"lsi-bridge.txt");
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
	write_call(got + 0x40 * ON_LIST, on_list, 0);
	write_call(got + 0x40 * ON_OLD_LIST, on_old_list, 0);
	write_call(got + 0x40 * ON_FOCUS_LIST, on_focus_list, 1);
	write_call(got + 0x40 * ON_TAP, on_tap, 0);
	write_call(got + 0x40 * ON_HOLD, on_hold, 0);
	DWORD unused;
	if (!VirtualProtect(got, 0x1000, PAGE_EXECUTE_READ, &unused)) { say("our code cannot run: doing nothing"); return; }
	FlushInstructionCache(GetCurrentProcess(), got, 0x1000);
	memset(prompts, 0, sizeof prompts);
	list_state = -1;
	next_look = 0;
	press_label = 0;
	press_heard = 0;
	find_list();
	look_at_list();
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
	page = got;
	HANDLE thread = CreateThread(NULL, 0, watch_mods, (void*)(LONG_PTR)InterlockedIncrement(&watch), 0, NULL);
	if (thread) CloseHandle(thread);
	else say("cannot look at the mods");
	host->on_unload(unload, NULL);
	host->on_tick(tick, NULL);
	say("ready, version " VERSION);
}
