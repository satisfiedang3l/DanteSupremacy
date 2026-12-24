#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string>
#include <windows.h>
#include <tlhelp32.h>
#include <fstream>
#include <vector>
#include <cstdint>
#include <initializer_list>

struct addrTable {
	static constexpr uintptr_t orbsBase = 0xCA5BA8; // From dmc3.exe
	// -- giving orbsBase sum respect

	// Offsets from the orbs address
	static constexpr uintptr_t VitalStarL = 0x14;
	static constexpr uintptr_t VitalStarS = 0x15;
	static constexpr uintptr_t HolyWater = 0x17;

	// Direct addresses
	static constexpr uintptr_t livehealth = 0x046DE39C;
	static constexpr uintptr_t MaxHealth = 0x046DE36C;
};

uintptr_t GetModuleBase(DWORD pid, const wchar_t* name)
{
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
	if (snap == INVALID_HANDLE_VALUE)
		return 0;

	MODULEENTRY32W me = {};
	me.dwSize = sizeof(me);
	uintptr_t base = 0;

	if (Module32FirstW(snap, &me))
	{
		do
		{
			if (_wcsicmp(me.szModule, name) == 0)
			{
				base = (uintptr_t)me.modBaseAddr;
				break;
			}
		} while (Module32NextW(snap, &me));
	}

	CloseHandle(snap);
	return base;
}

uintptr_t ResolvePointer(HANDLE hProc, uintptr_t address, std::initializer_list<uintptr_t> offsets)
{
	for (uintptr_t offset : offsets)
	{
		uintptr_t ptr = 0;
		if (!ReadProcessMemory(hProc, (LPCVOID)address, &ptr, sizeof(ptr), NULL) || ptr == 0)
			return 0;
		address = ptr + offset;
	}
	return address;
}

void MaxEveryFuckingThing()
{
	printf("START THE GAME U IDIOT");

	HWND hwnd = NULL;
	while (hwnd == NULL)
	{
		hwnd = FindWindowA("Devil May Cry 3", "Devil May Cry HD Collection");
		Sleep(1500);
	}

	printf("\nHandling Game ...\n");

	DWORD Pid = 0;
	GetWindowThreadProcessId(hwnd, &Pid);

	if (Pid != 0)
	{
		printf("Process ID Found %d\n", Pid);
	}
	else
	{
		printf("Process ID not Found\n");
		exit(1);
	}

	HANDLE hProc = OpenProcess(PROCESS_ALL_ACCESS, FALSE, Pid);
	if (hProc != NULL)
		printf("Process Handle Opened %p\n", (void*)hProc);
	else
		printf("Process Handle was not opened\n");

	uintptr_t dmcBase = GetModuleBase(Pid, L"dmc3.exe");

	const int MaxRedOrbs = 999999;
	const BYTE MaxItem = 99;
	const float MaxHealth = 20000.0f;

	bool f1WasDown = false;
	bool waitingShown = false;
	bool redraw = true;
	DWORD exitCode = 0;

	// Hiding that ugly ass cursor
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cursorInfo = { 1, FALSE };
	SetConsoleCursorInfo(hConsole, &cursorInfo);

	while (hProc != NULL && GetExitCodeProcess(hProc, &exitCode) && exitCode == STILL_ACTIVE)
	{
		bool f1Down = (GetAsyncKeyState(VK_F1) & 0x8000) != 0;
		bool f1clicked = f1Down && !f1WasDown;
		f1WasDown = f1Down;

		uintptr_t orbsAddr = ResolvePointer(hProc, dmcBase + addrTable::orbsBase, { 0x28, 0x158 });

		int currentValue = 0;
		BOOL ok = dmcBase && orbsAddr && ReadProcessMemory(hProc, (LPCVOID)orbsAddr, &currentValue, sizeof(currentValue), NULL);

		if (!ok || currentValue == 757935405 || currentValue == 12009 || currentValue == 65535)
		{
			if (!waitingShown)
			{
				system("cls");
				printf("Enter Any Game Load First...\n");
				waitingShown = true;
			}
			redraw = true;
			Sleep(100);
			continue;
		}
		waitingShown = false;

		if (f1clicked)
		{
			if (currentValue != MaxRedOrbs)
				WriteProcessMemory(hProc, (LPVOID)orbsAddr, &MaxRedOrbs, sizeof(MaxRedOrbs), NULL);

			WriteProcessMemory(hProc, (LPVOID)(orbsAddr + addrTable::VitalStarS), &MaxItem, sizeof(MaxItem), NULL);
			WriteProcessMemory(hProc, (LPVOID)(orbsAddr + addrTable::VitalStarL), &MaxItem, sizeof(MaxItem), NULL);
			WriteProcessMemory(hProc, (LPVOID)(orbsAddr + addrTable::HolyWater), &MaxItem, sizeof(MaxItem), NULL);
			WriteProcessMemory(hProc, (LPVOID)addrTable::livehealth, &MaxHealth, sizeof(MaxHealth), NULL);
			WriteProcessMemory(hProc, (LPVOID)addrTable::MaxHealth, &MaxHealth, sizeof(MaxHealth), NULL);
		}

		int orbsValue = 0;
		BYTE starS = 0, starL = 0, holy = 0;

		BOOL okOrbs = ReadProcessMemory(hProc, (LPCVOID)orbsAddr, &orbsValue, sizeof(orbsValue), NULL);
		BOOL okStarS = ReadProcessMemory(hProc, (LPCVOID)(orbsAddr + addrTable::VitalStarS), &starS, sizeof(starS), NULL);
		BOOL okStarL = ReadProcessMemory(hProc, (LPCVOID)(orbsAddr + addrTable::VitalStarL), &starL, sizeof(starL), NULL);
		BOOL okHoly = ReadProcessMemory(hProc, (LPCVOID)(orbsAddr + addrTable::HolyWater), &holy, sizeof(holy), NULL);

		if (redraw)
		{
			system("cls");
			printf("Press F1 to Max Everything\n");
			redraw = false;
		}

		COORD pos = { 0, 1 };
		SetConsoleCursorPosition(hConsole, pos);

		if (okOrbs) printf("Red Orbs: %-11d\n", orbsValue);
		else        printf("Red Orbs: %-11s\n", "N/A");

		if (okStarS) printf("VitalStarS: %-11d\n", starS);
		else         printf("VitalStarS: %-11s\n", "N/A");

		if (okStarL) printf("VitalStarL: %-11d\n", starL);
		else         printf("VitalStarL: %-11s\n", "N/A");

		if (okHoly) printf("Holy Water: %-11d\n", holy);
		else        printf("Holy Water: %-11s\n", "N/A");

		fflush(stdout);
		Sleep(50);
	}

	if (hProc != NULL)
		CloseHandle(hProc);

	cursorInfo.bVisible = TRUE;
	SetConsoleCursorInfo(hConsole, &cursorInfo);

	printf("\nthe game has been closed or smth\n");
	Sleep(1200);
}

bool BackupSave(const char* path)
{
	// backing Up the save just to not get cuss
	std::string target = path;
	size_t dot = target.find_last_of('.');
	size_t slash = target.find_last_of("\\/");

	if (dot != std::string::npos && (slash == std::string::npos || dot > slash))
		target.erase(dot);
	target += ".satisfied";

	char fullPath[MAX_PATH] = "";
	GetFullPathNameA(target.c_str(), MAX_PATH, fullPath, NULL);

	if (CopyFileA(path, target.c_str(), TRUE))
	{
		printf("Backup created at: %s\n", fullPath);
		return true;
	}

	if (GetLastError() == ERROR_FILE_EXISTS)
	{
		printf("Backup already exists at: %s\n", fullPath);
		return true;
	}

	return false;
}

int HexEditing()
{
	printf("close the game before doing this !!");

	char p4th[512] = "";

	printf("\nPut the save file path, its usually at (C:\\Program Files (x86)\\Steam\\userdata\\<UrSteamID>\\631510\\remote\\dmc3.sav) : ");

	int c;
	while ((c = getchar()) != '\n' && c != EOF) {}

	fgets(p4th, sizeof(p4th), stdin);
	p4th[strcspn(p4th, "\n")] = '\0';
	const char* path = p4th;

	size_t len = strlen(p4th);
	if (len >= 2 && p4th[0] == '"' && p4th[len - 1] == '"')
	{
		p4th[len - 1] = '\0';
		path = p4th + 1;
	}

	if (!BackupSave(path))
	{
		printf("Backup failed, the save file was not changed.\n");
		return 1;
	}

	std::fstream file(path, std::ios::in | std::ios::out | std::ios::binary);

	if (!file.is_open())
	{
		printf("Failed to open file!\n");
		return 1;
	}

	printf("File opened successfully!\n");

	struct Patch {
		uint64_t offset;
		std::vector<uint8_t> bytes;
	};

	std::vector<Patch> patches = {
		{ 0x004, { 0xD4 } },
		{ 0x008, { 0x1F, 0xDF, 0xFF, 0xBF, 0xFF, 0xFF, 0xFF, 0xFF } },
		{ 0x010, { 0xFF, 0x3F, 0xFF, 0xFF, 0x01 } },
		{ 0x018, { 0xFD, 0x07, 0x10 } },
	};

	for (const auto& patch : patches)
	{
		file.seekp(static_cast<std::streamoff>(patch.offset), std::ios::beg);

		if (!file)
		{
			printf("Seek failed!\n");
			return 1;
		}

		file.write(
			reinterpret_cast<const char*>(patch.bytes.data()),
			static_cast<std::streamsize>(patch.bytes.size())
		);

		if (!file)
		{
			printf("Write failed at offset: %llx\n", static_cast<unsigned long long>(patch.offset));
			return 1;
		}

		printf("Patched offset: 0x%llx\n", static_cast<unsigned long long>(patch.offset));
	}

	file.flush();
	file.close();

	std::string full = path;
	std::string folder = full.substr(0, full.find_last_of("\\/"));

	// im lazy af
	ShellExecuteA(NULL, "explore", folder.c_str(), NULL, NULL, SW_SHOWNORMAL);
	printf("All patches applied!\nu can run the game now\n");

	return 0;
}

int main()
{
	SetConsoleTitleA("Dante Supremacy");

	while (true)
	{
		system("cls");
		printf("=================================\nDante Big Fan\n=================================\n"
			"1. Maxing everything\n2. Apply all cheat codes to my save\n3. Exit\n-> ");

		int choice = 0;
		if (scanf_s("%d", &choice) != 1)
		{
			int c;
			while ((c = getchar()) != '\n' && c != EOF) {}
			if (c == EOF)
				break;
			continue;
		}

		if (choice == 1)
			MaxEveryFuckingThing();
		else if (choice == 2){
			HexEditing();
			system("pause");
		}
		else if (choice == 3) {
			system("start https://github.com/satisfiedang3l");
			break;
		}
	}

	return 0;
}
