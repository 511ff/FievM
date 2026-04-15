#include "GlobalKeyboardInput.hpp"
#include "Interface.hpp"
#include <Cheat/Options.hpp>
#include <Cheat/Cheat.hpp>
#include <Cheat/ConfigSystem.hpp>
#include <FrameWork/Dependencies/ImGui/imgui_settings.h>
#include <FrameWork/Render/Assets/MenuFonts.hpp>
#include <FrameWork/Render/Assets/Textures.hpp>
#include <FrameWork/Dependencies/ImGui/imgui_edited.hpp>
#include "FrameWork/Dependencies/ImGui/imgui_internal.h"
#include "FrameWork/auth.hpp"
#include <io.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <FrameWork/Dependencies/ImGui/imgui.h>
#include "FrameWork/Render/Assets/imfilebrowser.h"
#include <d3d11.h>
#include <FrameWork/Dependencies/curl/curl.h>
#include <strsafe.h>
#include <windows.h>
#include "Cheat/FivemSDK/Fivem.hpp"
#include "Cheat/FivemSDK/Offsets.hpp"
#include <random>

inline Cheat::ConfigManager ConfigManager;

using namespace KeyAuth;

std::string name = XorStr("TD PREMIUN");
std::string ownerid = XorStr("6DJovTtf1V");
std::string secret = XorStr("8320f413cef3a43324ac2718a3af8eba7629796de7e0c2f49bd33fdaf21e7756");
std::string version = XorStr("1.0");
std::string url = "https://keyauth.win/api/1.1/";
std::string sslPin = "ssl pin key (optional)";

struct MarkerT
{
	Vector3D Position;
	std::string Name;
};

const char* const KeyNames[] =
{
	"None",
	"Left Button",
	"Right Button",
	"Cancel",
	"Mouse Button",
	"Mouse 5",
	"Mouse 6",
	"Unknown99",
	"Backspace",
	"TAB",
	"Unknown98",
	"Unknown97",
	"Clear",
	"Enter",
	"Unknown96",
	"Unknown95",
	"Shift",
	"Control",
	"ALT",
	"Pause",
	"Capital",
	"Kana",
	"Unknown94",
	"Junja",
	"Final",
	"Kanji",
	"Unknown93",
	"Escape",
	"Convert",
	"Nonconvert",
	"Accpet",
	"Mode Changer",
	"Space",
	"Prior",
	"Next",
	"End",
	"Home",
	"Left",
	"Up",
	"Right",
	"Down",
	"Select",
	"Print",
	"Execute",
	"Snapshot",
	"Insert",
	"Delete",
	"Help",
	"0",
	"1",
	"2",
	"3",
	"4",
	"5",
	"6",
	"7",
	"8",
	"9",
	"Unknown1",
	"Unknown2",
	"Unknown3",
	"Unknown4",
	"Unknown5",
	"Unknown6",
	"Unknown7",
	"A",
	"B",
	"C",
	"D",
	"E",
	"F",
	"G",
	"H",
	"I",
	"J",
	"K",
	"L",
	"M",
	"N",
	"O",
	"P",
	"Q",
	"R",
	"S",
	"T",
	"U",
	"V",
	"W",
	"X",
	"Y",
	"Z",
	"Left Windows",
	"Right Windows",
	"Apps",
	"Unknown92",
	"Sleep",
	"Numpad 0",
	"Numpad 1",
	"Numpad 2",
	"Numpad 3",
	"Numpad 4",
	"Numpad 5",
	"Numpad 6",
	"Numpad 7",
	"Numpad 8",
	"Numpad 9",
	"Multiply",
	"Add",
	"Separator",
	"Subtract",
	"Decimal",
	"Divided",
	"F1",
	"F2",
	"F3",
	"F4",
	"F5",
	"F6",
	"F7",
	"F8",
	"F9",
	"F10",
	"F11",
	"F12",
	"F13",
	"F14",
	"F15",
	"F16",
	"F17",
	"F18",
	"F19",
	"F20",
	"F21",
	"F22",
	"F23",
	"F24",
	"Unknown8",
	"Unknown9",
	"Unknown10",
	"Unknown11",
	"Unknown12",
	"Unknown13",
	"Unknown14",
	"Unknown15",
	"NumLock16",
	"Scroll",
	"VK_OEM_NEC_EQUAL",
	"VK_OEM_FJ_MASSHOU",
	"VK_OEM_FJ_TOUROKU",
	"VK_OEM_FJ_LOYA",
	"VK_OEM_FJ_ROYA",
	"Unknown17",
	"Unknown18",
	"Unknown19",
	"Unknown20",
	"Unknown21",
	"Unknown22",
	"Unknown23",
	"Unknown24",
	"Unknown25",
	"Left Shift",
	"Right Shift",
	"Left Control",
	"Right Control",
	"Left Menu",
	"Right Menu"
};

std::vector<MarkerT> MarkerList;
std::string BoxDescription = "Draw a box around the player";

const char* pageNames[] = { "Aimbot", "Silent", "Trigger", "Visuals", "Misc", "Player List", "Vehicle List", "Config"};
char SearchBar[120] = { "" };
const ImVec2 buttonSize(125, 35);
static float tab_alpha = 0.f; static float tab_add; static int active_tab = 0;
bool interactive = false;
float tab_right = 0, tab_left = 0;
int page = 0;
static bool trollmenu = false;
static bool pvpmenu = true;
static bool aftermenu = true;
static bool OffsetsFinder = true;
static bool tpmenu = false;
static bool tabtpls1 = false;
static bool tabtpls2 = false;
std::chrono::steady_clock::time_point lastFrameTime = std::chrono::steady_clock::now();
float deltaTime = 1.0f;
bool originalPosition;
bool isTeleported = false;
bool LoginCheck = false;
char PassWord[50] = "";
char Licence[50] = "";
char UserName[50] = "";
char RgPassWord[50] = "";
char RgUserName[50] = "";
bool IsValidChar(char c) {
	return (c >= '0' && c <= '9') ||
		(c >= 'a' && c <= 'z') ||
		(c >= 'A' && c <= 'Z') ||
		(c == '-') ||
		(c == '.') ||
		(c == ',') ||
		(c == ' ');
}

static int selectedIndex = 0;
static DWORD lastKeyPressTime = 0;
static int menuLevel = 0;

static const int maxMenuSize = 5;
static const char* mainMenuItems[maxMenuSize] = { "Opciones", "Submenu 1", "Submenu 2", "Salir" };
static const char* submenu1Items[3] = { "Opción 1", "Opción 2" };
static const char* submenu2Items[3] = { "Opción A", "Opción B" };

const char** currentMenu = mainMenuItems;
int menuSize = maxMenuSize;

bool isKeyPressed(int key)
{
	return GetAsyncKeyState(key) & 0x8000;
}

namespace fs = std::filesystem;


extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
namespace FrameWork
{
	void Interface::Initialize(HWND Window, HWND TargetWindow, ID3D11Device* Device, ID3D11DeviceContext* DeviceContext)
	{
		hWindow = Window;
		IDevice = Device;

		ImGui::CreateContext();
		ImGui_ImplWin32_Init(hWindow);
		ImGui_ImplDX11_Init(Device, DeviceContext);

		ConfigManager.Setup();

		MarkerList.push_back({ Vector3D(212.6681f, -813.7118f, 30.7386f), XorStr("Meeting Point") });
		MarkerList.push_back({ Vector3D(99.7721f, -743.7130f, 45.7547f), XorStr("FIB-Tower") });
		MarkerList.push_back({ Vector3D(-1039.2391f, -2666.4702f, 13.8307f), XorStr("Airport") });
		MarkerList.push_back({ Vector3D(3627.5176f, 3754.3137f, 28.5157f), XorStr("Humanlabs") });
		MarkerList.push_back({ Vector3D(1404.8857f, 3162.1936f, 40.4341f), XorStr("Sandyshores Airfield") });
		MarkerList.push_back({ Vector3D(-2326.4241f, 3053.1711f, 32.8150f), XorStr("Armybase") });
		MarkerList.push_back({ Vector3D(501.6581f, 5604.9321f, 797.9105f), XorStr("Mount Chiliad") });
		MarkerList.push_back({ Vector3D(-1448.0753f, -766.6392f, 23.5332f), XorStr("Del Perro Pier") });
		MarkerList.push_back({ Vector3D(298.7408f, -581.9695f, 43.2608f), XorStr("Pillbox") });
	}

	void Interface::UpdateStyle()
	{
		ImGuiIO& io = ImGui::GetIO();

		ImGuiStyle* Style = &ImGui::GetStyle();
		Style->WindowPadding = ImVec2(10, 10);
		Style->ItemSpacing = ImVec2(20, 20);
		Style->WindowBorderSize = 0;
		Style->ScrollbarSize = 10.f;

		ImFontConfig cfg;

		font::inter_medium_widget = io.Fonts->AddFontFromMemoryTTF(inter_medium, sizeof(inter_medium), 14.5f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
		font::inter_medium_small = io.Fonts->AddFontFromMemoryTTF(inter_medium, sizeof(inter_medium), 14.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
		font::inter_medium_big = io.Fonts->AddFontFromMemoryTTF(inter_bold, sizeof(inter_bold), 25.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
		font::inter_bold = io.Fonts->AddFontFromMemoryTTF(inter_bold, sizeof(inter_bold), 17.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
		font::icomoon = io.Fonts->AddFontFromMemoryTTF(icomoon, sizeof(icomoon), 17.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
		font::icomoon_default = io.Fonts->AddFontFromMemoryTTF(icomoon, sizeof(icomoon), 20.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());

		D3DX11_IMAGE_LOAD_INFO info; ID3DX11ThreadPump* pump{ nullptr };
		if (texture::preview == nullptr) D3DX11CreateShaderResourceViewFromMemory(IDevice, preview, sizeof(preview), &info, pump, &texture::preview, 0);

		if (texture::ragebot == nullptr) D3DX11CreateShaderResourceViewFromMemory(IDevice, ragebot, sizeof(ragebot), &info, pump, &texture::ragebot, 0);
		if (texture::legitbot == nullptr) D3DX11CreateShaderResourceViewFromMemory(IDevice, legitbot, sizeof(legitbot), &info, pump, &texture::legitbot, 0);

		if (texture::visuals == nullptr) D3DX11CreateShaderResourceViewFromMemory(IDevice, visuals, sizeof(visuals), &info, pump, &texture::visuals, 0);
		if (texture::misc == nullptr) D3DX11CreateShaderResourceViewFromMemory(IDevice, misc, sizeof(misc), &info, pump, &texture::misc, 0);
		if (texture::world == nullptr) D3DX11CreateShaderResourceViewFromMemory(IDevice, world, sizeof(world), &info, pump, &texture::world, 0);
		if (texture::settings == nullptr) D3DX11CreateShaderResourceViewFromMemory(IDevice, settings, sizeof(settings), &info, pump, &texture::settings, 0);

		Assets::Initialize(IDevice);

		ImGuiStyle& style = ImGui::GetStyle();

		style.Alpha = 1.0f;
		style.DisabledAlpha = 1.0f;
		style.WindowPadding = ImVec2(12.0f, 12.0f);
		style.WindowRounding = 5.5f;
		style.WindowBorderSize = 0.0f;
		style.WindowMinSize = ImVec2(20.0f, 20.0f);
		style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
		style.WindowMenuButtonPosition = ImGuiDir_Right;
		style.ChildRounding = 0.0f;
		style.ChildBorderSize = 1.0f;
		style.PopupRounding = 0.0f;
		style.PopupBorderSize = 1.0f;
		style.FramePadding = ImVec2(20.0f, 3.400000095367432f);
		style.FrameRounding = 11.89999961853027f;
		style.FrameBorderSize = 0.0f;
		style.ItemSpacing = ImVec2(4.300000190734863f, 5.5f);
		style.ItemInnerSpacing = ImVec2(7.099999904632568f, 1.799999952316284f);
		style.CellPadding = ImVec2(12.10000038146973f, 9.199999809265137f);
		style.IndentSpacing = 0.0f;
		style.ColumnsMinSpacing = 4.900000095367432f;
		style.ScrollbarSize = 11.60000038146973f;
		style.ScrollbarRounding = 15.89999961853027f;
		style.GrabMinSize = 3.700000047683716f;
		style.GrabRounding = 20.0f;
		style.TabRounding = 0.0f;
		style.TabBorderSize = 0.0f;
		style.TabMinWidthForCloseButton = 0.0f;
		style.ColorButtonPosition = ImGuiDir_Right;
		style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
		style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

		style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.2745098173618317f, 0.3176470696926117f, 0.4509803950786591f, 1.0f);
		style.Colors[ImGuiCol_WindowBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
		style.Colors[ImGuiCol_ChildBg] = ImVec4(0.0f, 0.0f, 0.0f, 0.85f);
		style.Colors[ImGuiCol_PopupBg] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
		style.Colors[ImGuiCol_Border] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
		style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
		style.Colors[ImGuiCol_FrameBg] = ImVec4(0.1120669096708298f, 0.1262156516313553f, 0.1545064449310303f, 1.0f);
		style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
		style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
		style.Colors[ImGuiCol_TitleBg] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
		style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
		style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
		style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.09803921729326248f, 0.105882354080677f, 0.1215686276555061f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
		style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
		style.Colors[ImGuiCol_CheckMark] = ImVec4(0.1686f, 0.1176f, 0.9294f, 1.0f);
		style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.1686f, 0.1176f, 0.9294f, 1.0f);
		style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.1686f, 0.1176f, 0.9294f, 1.0f);
		style.Colors[ImGuiCol_Button] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
		style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.1821731775999069f, 0.1897992044687271f, 0.1974248886108398f, 1.0f);
		style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.1545050293207169f, 0.1545048952102661f, 0.1545064449310303f, 1.0f);
		style.Colors[ImGuiCol_Header] = ImVec4(0.1414651423692703f, 0.1629818230867386f, 0.2060086131095886f, 1.0f);
		style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.1072951927781105f, 0.107295036315918f, 0.1072961091995239f, 1.0f);
		style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
		style.Colors[ImGuiCol_Separator] = ImVec4(0, 0, 0, 1.0f);
		style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.1568627506494522f, 0.1843137294054031f, 0.250980406999588f, 1.0f);
		style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.1568627506494522f, 0.1843137294054031f, 0.250980406999588f, 1.0f);
		style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.1459212601184845f, 0.1459220051765442f, 0.1459227204322815f, 1.0f);
		style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.9725490212440491f, 1.0f, 0.4980392158031464f, 1.0f);
		style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.999999463558197f, 1.0f, 0.9999899864196777f, 1.0f);
		style.Colors[ImGuiCol_Tab] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
		style.Colors[ImGuiCol_TabHovered] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
		style.Colors[ImGuiCol_TabActive] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
		style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
		style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.1249424293637276f, 0.2735691666603088f, 0.5708154439926147f, 1.0f);
		style.Colors[ImGuiCol_PlotLines] = ImVec4(0.5215686559677124f, 0.6000000238418579f, 0.7019608020782471f, 1.0f);
		style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.03921568766236305f, 0.9803921580314636f, 0.9803921580314636f, 1.0f);
		style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.8841201663017273f, 0.7941429018974304f, 0.5615870356559753f, 1.0f);
		style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.9570815563201904f, 0.9570719599723816f, 0.9570761322975159f, 1.0f);
		style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
		style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
		style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
		style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
		style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(0.09803921729326248f, 0.105882354080677f, 0.1215686276555061f, 1.0f);
		style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.9356134533882141f, 0.9356129765510559f, 0.9356223344802856f, 1.0f);
		style.Colors[ImGuiCol_DragDropTarget] = ImVec4(0.4980392158031464f, 0.5137255191802979f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.266094446182251f, 0.2890366911888123f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(0.4980392158031464f, 0.5137255191802979f, 1.0f, 1.0f);
		style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.196078434586525f, 0.1764705926179886f, 0.5450980663299561f, 0.501960813999176f);
		style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.196078434586525f, 0.1764705926179886f, 0.5450980663299561f, 0.501960813999176f);
		style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.5f);
		style.Colors[ImGuiCol_Border] = ImVec4(0.0f, 0.0f, 0.0f, 0.8f);
	}

namespace {
	struct GlobalKeyboardInputInit {
		GlobalKeyboardInputInit() { GlobalKeyboardInput::InstallHook(); }
		~GlobalKeyboardInputInit() { GlobalKeyboardInput::RemoveHook(); }
	} _globalKeyboardInputInit;
}

struct MenuParticle {
	ImVec2 position;
	ImVec2 velocity;
};

class MenuConstellation {
public:
	std::vector<MenuParticle> particles;
	ImVec2 area;
	int maxParticles;

	MenuConstellation(int maxParticles, ImVec2 area) {
		this->maxParticles = maxParticles;
		this->area = area;
		particles.resize(maxParticles);
		srand((unsigned)time(0) + 12345);
		for (auto& p : particles) {
			ResetParticle(p);
		}
	}

	void ResetParticle(MenuParticle& p) {
		p.position = ImVec2((float)(rand() % (int)area.x), (float)(rand() % (int)area.y));
		p.velocity = ImVec2((float)((rand() % 200 - 100) / 200.0f), (float)((rand() % 200 - 100) / 200.0f));
	}

	void Update(float deltaTime) {
		for (auto& p : particles) {
			p.position.x += p.velocity.x * deltaTime * 120.0f;
			p.position.y += p.velocity.y * deltaTime * 120.0f;
			if (p.position.x < 0.0f || p.position.x > area.x) {
				p.velocity.x = -p.velocity.x;
				p.position.x = ImClamp(p.position.x, 0.0f, area.x);
			}
			if (p.position.y < 0.0f || p.position.y > area.y) {
				p.velocity.y = -p.velocity.y;
				p.position.y = ImClamp(p.position.y, 0.0f, area.y);
			}
		}
	}

	void Render(ImDrawList* draw_list, ImVec2 win_pos) {
		float maxDist = 80.0f;
		ImU32 lineColor = IM_COL32(180, 180, 255, 60);
		for (size_t i = 0; i < particles.size(); ++i) {
			for (size_t j = i + 1; j < particles.size(); ++j) {
				ImVec2 delta = particles[j].position - particles[i].position;
				float dist2 = delta.x * delta.x + delta.y * delta.y;
				if (dist2 < maxDist * maxDist) {
					float alpha = 0.25f + 0.75f * (1.0f - sqrtf(dist2) / maxDist);
					ImU32 col = IM_COL32(180, 180, 255, (int)(60 * alpha));
					draw_list->AddLine(win_pos + particles[i].position, win_pos + particles[j].position, col, 1.0f);
				}
			}
		}
		for (const auto& p : particles) {
			draw_list->AddCircleFilled(win_pos + p.position, 2.0f, IM_COL32(200, 200, 255, 120));
		}
	}
};

static int menuConstellationParticles = 48;
static MenuConstellation menuConstellation(menuConstellationParticles, ImVec2(805, 500));


	struct FallingDot {
		ImVec2 position;
		float speed;
		ImU32 color;
	};

	std::vector<FallingDot> dots;

	void InitializeDots(int count, ImVec2 screen_size) {
		dots.clear();
		for (int i = 0; i < count; ++i) {
			dots.push_back({
				ImVec2(static_cast<float>(rand() % static_cast<int>(screen_size.x)),
					   static_cast<float>(rand() % static_cast<int>(screen_size.y))),
				1.0f,
				IM_COL32(255, 255, 255, 255)
				});
		}
	}

	void RenderFallingDots(ImDrawList* draw_list, ImVec2 screen_size) {
		for (auto& dot : dots) {
			draw_list->AddCircleFilled(dot.position, 3.0f, dot.color);

			dot.position.y += dot.speed;

			if (dot.position.y > screen_size.y) {
				dot.position.y = -5.0f;
				dot.position.x = static_cast<float>(rand() % static_cast<int>(screen_size.x));
			}
		}
	}

	struct Particle {
		ImVec2 position;
		ImVec2 velocity;
	};

	class ParticleSystem {
	public:
		std::vector<Particle> particles;
		ImVec2 area;
		int maxParticles;

		ParticleSystem(int maxParticles, ImVec2 area) {
			this->maxParticles = maxParticles;
			this->area = area;
			particles.resize(maxParticles);
			srand((unsigned)time(0));

			for (auto& p : particles) {
				ResetParticle(p);
			}
		}

		void ResetParticle(Particle& p) {
			p.position = ImVec2((float)(rand() % (int)area.x), (float)(rand() % (int)area.y));
			p.velocity = ImVec2((float)((rand() % 200 - 100) / 100.0f), (float)((rand() % 200 - 100) / 100.0f));
		}

		void UpdateParticles(float deltaTime) {
			for (auto& p : particles) {
				p.position.x += p.velocity.x * deltaTime * 200.0f;
				p.position.y += p.velocity.y * deltaTime * 200.0f;

				if (p.position.x <= 0.0f || p.position.x >= area.x) {
					p.velocity.x = -p.velocity.x;
					p.position.x = ImClamp(p.position.x, 0.0f, area.x);
				}
				if (p.position.y <= 0.0f || p.position.y >= area.y) {
					p.velocity.y = -p.velocity.y;
					p.position.y = ImClamp(p.position.y, 0.0f, area.y);
				}
			}

			float radius = 3.0f;
			for (size_t i = 0; i < particles.size(); ++i) {
				for (size_t j = i + 1; j < particles.size(); ++j) {
					ImVec2 delta = particles[j].position - particles[i].position;
					float dist2 = delta.x * delta.x + delta.y * delta.y;
					float minDist = 2 * radius;
					if (dist2 < minDist * minDist && dist2 > 0.0001f) {
						float dist = sqrtf(dist2);
						ImVec2 normal = delta / dist;
						float overlap = 0.5f * (minDist - dist);
						particles[i].position -= normal * overlap;
						particles[j].position += normal * overlap;
						ImVec2 vi = particles[i].velocity;
						particles[i].velocity = particles[j].velocity;
						particles[j].velocity = vi;
					}
				}
			}
		}

		void RenderParticles() {
			ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
			for (const auto& p : particles) {
				draw_list->AddCircleFilled(p.position, 3.0f, IM_COL32(255, 255, 255, 255));
			}
		}
	};

	static ParticleSystem particleSystem(150, ImVec2(1920, 1080));

	void Interface::RenderGui()
	{

	if (!bIsMenuOpen)
		return;

	auto currentFrameTime = std::chrono::steady_clock::now();
	deltaTime = std::chrono::duration<float, std::milli>(currentFrameTime - lastFrameTime).count() / 1000.0f;
	lastFrameTime = currentFrameTime;


	ImVec2 screen_size = ImGui::GetIO().DisplaySize;

	particleSystem.area = screen_size;
	if (g_Options.General.dotsenabled) {
		particleSystem.UpdateParticles(ImGui::GetIO().DeltaTime);
		particleSystem.RenderParticles();
	}

	if (g_Options.General.backgroundblack) {
		static ImU32 background_color = ImGui::ColorConvertFloat4ToU32(ImVec4(0.07f, 0.07f, 0.07f, 0.6f));
		ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
		draw_list->AddRectFilled(ImVec2(0, 0), screen_size, background_color);
	}

			if (GetAsyncKeyState(g_Options.General.PanicKey) & 0x8000) {
				g_Options.General.ShutDown = true;
				ExitProcess(0);
			}

			if (GetAsyncKeyState(g_Options.General.HealthKey) & 0x8000) {
				g_Options.Misc.Exploits.LocalPlayer.revive = true;
			}
			if (GetAsyncKeyState(g_Options.General.ArmorKey) & 0x8000) {
				g_Options.Misc.Exploits.LocalPlayer.armor = true;
			}
			if (GetAsyncKeyState(g_Options.General.KillKey) & 0x8000) {
				g_Options.Misc.Exploits.LocalPlayer.kill = true;
			}

			if (g_Options.General.menufpsenabled == true) {
				ImGui::SetNextWindowBgAlpha(0.3f);
				ImGui::SetNextWindowPos({ 20, 20 });
				ImGui::Begin("FPS Counter", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove);

				static int cachedBuild = -1;
				if (cachedBuild == -1) {
					cachedBuild = Cheat::GetBuild();
				}

				if (cachedBuild > 0)
					ImGui::Text("Build: %d", cachedBuild);
				else
					ImGui::Text("Build: No detectado");

				ImGui::End();
			}

			if (menuLevel == 1) {
				currentMenu = submenu1Items;
				menuSize = 3;
			}

			else if (menuLevel == 2) {
				currentMenu = submenu2Items;
				menuSize = 3;
			}

		if (tpmenu == true) {

			ImGui::SetNextWindowPos({ 0, 0 });
			ImGui::SetNextWindowSize({ 7680 , 4320 });
			ImGui::SetNextWindowBgAlpha(0.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 10));
			ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.05f, 0.05f, 0.05f, 1.00f));
			ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.07f, 0.07f, 0.07f, 1.00f));

			ImGui::Begin(XorStr("tpcustoms"), NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBringToFrontOnFocus);
			{
				ImGui::SetNextWindowPos({ 415, 289 });
				ImGui::SetNextWindowSize({ 500, 500 });
				ImGui::SetNextWindowBgAlpha(0.95f);
				ImGui::Begin(XorStr("tplostantos"), NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
				{
					if (g_Options.General.menushade == true) {
						ImVec2 window_pos = ImGui::GetWindowPos();
						ImVec2 window_size = ImGui::GetWindowSize();

						const float shadow_margin = 1.0f;

						ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

						for (int i = 0; i < 2; ++i) {
							float alpha = 50 - (i * 20);
							float margin = shadow_margin + i * 1.0f;
							draw_list->AddRectFilled(
								ImVec2(window_pos.x - margin, window_pos.y - margin),
								ImVec2(window_pos.x + window_size.x + margin, window_pos.y + window_size.y + margin),
								IM_COL32(0, 0, 0, (int)alpha),
								12.0f
							);
						}
					}

					if (tabtpls1 == true) {

						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Teleports Los Santos");
						ImGui::Separator();

						if (ImGui::Button("Teleport to Pillbox Hospital", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D pillboxCoords = { 298.7408f, -581.9695f, 43.2608f };

							MarkerList.push_back({ pillboxCoords, XorStr("Pillbox Hospital") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								pillboxCoords,
								pillboxCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Ocean Hospital", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D oceanhospitalCoords = { -1868.7988f, -359.4629f, 49.4183f };

							MarkerList.push_back({ oceanhospitalCoords, XorStr("Ocean Hospital") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								oceanhospitalCoords,
								oceanhospitalCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Del Perro Pier", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D delPerroPierCoords = { -1448.0753f, -766.6392f, 23.5332f };

							MarkerList.push_back({ delPerroPierCoords, XorStr("Del Perro Pier") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								delPerroPierCoords,
								delPerroPierCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Mount Chiliad", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D mountChiliadCoords = { 501.6581f, 5604.9321f, 797.9105f };

							MarkerList.push_back({ mountChiliadCoords, XorStr("Mount Chiliad") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								mountChiliadCoords,
								mountChiliadCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Armybase", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D armybaseCoords = { -2326.4241f, 3053.1711f, 32.8150f };

							MarkerList.push_back({ armybaseCoords, XorStr("Armybase") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								armybaseCoords,
								armybaseCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Sandy Shores Airfield", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D sandyshoresCoords = { 1404.8857f, 3162.1936f, 40.4341f };

							MarkerList.push_back({ sandyshoresCoords, XorStr("Sandy Shores Airfield") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								sandyshoresCoords,
								sandyshoresCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Humanlabs", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D humanlabsCoords = { 3627.5176f, 3754.3137f, 28.5157f };

							MarkerList.push_back({ humanlabsCoords, XorStr("Humanlabs") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								humanlabsCoords,
								humanlabsCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Airport", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D airportCoords = { -1039.2391f, -2666.4702f, 13.8307f };

							MarkerList.push_back({ airportCoords, XorStr("Airport") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								airportCoords,
								airportCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to FIB Tower", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D fibTowerCoords = { 99.7721f, -743.7130f, 45.7547f };

							MarkerList.push_back({ fibTowerCoords, XorStr("FIB Tower") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								fibTowerCoords,
								fibTowerCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Meeting Point", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D meetingPointCoords = { 212.6681f, -813.7118f, 30.7386f };

							MarkerList.push_back({ meetingPointCoords, XorStr("Meeting Point") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								meetingPointCoords,
								meetingPointCoords,
								true
							);
						}

						if (ImGui::Button("Teleport to Central Garage", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

							Vector3D centralgarageCoords = { 273.5502f, -740.4359f, 34.6399f };

							MarkerList.push_back({ centralgarageCoords, XorStr("Central Garage") });

							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								centralgarageCoords,
								centralgarageCoords,
								true
							);
						}

 
						if (ImGui::Button("Next Page -->", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							tabtpls1 = false;
							tabtpls2 = true;
						}

						ImGui::Separator();
					}

					if (tabtpls2 == true) {

						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Teleports Los Santos");
						ImGui::Separator();

						if (ImGui::Button("Teleport to Central Commissioner", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
							Vector3D centralcommissionerCoords = { 436.4097f, -976.7567f, 30.7222f };

 
							MarkerList.push_back({ centralcommissionerCoords, XorStr("Central Commissioner") });

 
							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								centralcommissionerCoords,
								centralcommissionerCoords,
								true
							);
						}

 
						if (ImGui::Button("Teleport to Police Garage", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
							Vector3D policegarageCoords = { 454.6946f, -1003.4241f, 26.1891f };

 
							MarkerList.push_back({ policegarageCoords, XorStr("Police Garage") });

 
							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								policegarageCoords,
								policegarageCoords,
								true
							);
						}

 
						if (ImGui::Button("Teleport to Inside the Police Garage (Custom Garage)", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
							Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
							Vector3D intotherpolicegarageCoords = { 452.2442f, -997.5749f, 25.6998f };

 
							MarkerList.push_back({ intotherpolicegarageCoords, XorStr("Police Garage") });

 
							Cheat::g_Fivem.TeleportToObject(
								(uint64_t)LocalPlayer,
								LocalPlayer->GetNavigation(),
								LocalPlayer->GetModelInfo(),
								intotherpolicegarageCoords,
								intotherpolicegarageCoords,
								true
							);
						}

 
						if (ImGui::Button("<-- Previous Page", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

							tabtpls1 = true;
							tabtpls2 = false;
						}

						ImGui::Separator();
					}
				}


				ImGui::SetNextWindowPos({ 1081, 289 });
				ImGui::SetNextWindowSize({ 500, 500 });
				ImGui::SetNextWindowBgAlpha(0.95f);
				ImGui::Begin(XorStr("tplibertycity"), NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
				{
					if (g_Options.General.menushade == true) {
 
						ImVec2 window_pos = ImGui::GetWindowPos();
						ImVec2 window_size = ImGui::GetWindowSize();

 
						const float shadow_margin = 1.0f;

 
						ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
 
						for (int i = 0; i < 2; ++i) {
							float alpha = 50 - (i * 20);
							float margin = shadow_margin + i * 1.0f;
							draw_list->AddRectFilled(
								ImVec2(window_pos.x - margin, window_pos.y - margin),
								ImVec2(window_pos.x + window_size.x + margin, window_pos.y + window_size.y + margin),
								IM_COL32(0, 0, 0, (int)alpha),
								12.0f
							);
						}
					}

					ImGui::Separator();
					ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Teleports Liberty City");
					ImGui::Separator();

 
					if (ImGui::Button("Teleport to Central Bank", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D market1Coords = { 5155.09f, -3722.67f, 14.75f };

 
						MarkerList.push_back({ market1Coords, XorStr("Central Bank") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							market1Coords,
							market1Coords,
							true
						);
					}

 
					if (ImGui::Button("Teleport to Northwest Hospital", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D market1Coords = { 3886.46f,-1988.62f, 22.37f };

 
						MarkerList.push_back({ market1Coords, XorStr("Northwest Hospital") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							market1Coords,
							market1Coords,
							true
						);
					}

					if (ImGui::Button("Teleport to Market 1", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

						Vector3D market1Coords = { 4154.44f, -1903.69f, 25.49f };

						MarkerList.push_back({ market1Coords, XorStr("Market 1") });

						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							market1Coords,
							market1Coords,
							true
						);
					}

 
					if (ImGui::Button("Teleport to Market 2", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D market2Coords = { 5294.02f, -2131.97f, 14.56f };

 
						MarkerList.push_back({ market2Coords, XorStr("Market 2") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							market2Coords,
							market2Coords,
							true
						);
					}

 
					if (ImGui::Button("Teleport to Market 3", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D market3Coords = { 4742.48f, -2205.85f, 9.97f };

 
						MarkerList.push_back({ market3Coords, XorStr("Market 3") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							market3Coords,
							market3Coords,
							true
						);
					}

 
					if (ImGui::Button("Teleport to Aiport", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D airportCoords = { 7975.38f, -2831.98f, 5.81f };

 
						MarkerList.push_back({ airportCoords, XorStr("Aiport") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							airportCoords,
							airportCoords,
							true
						);
					}

 
					if (ImGui::Button("Teleport to Aiport Welcome", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D airportWelcomeCoords = { 7552.08f, -2879.59f, 6.08f };

 
						MarkerList.push_back({ airportWelcomeCoords, XorStr("Aiport Welcome") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							airportWelcomeCoords,
							airportWelcomeCoords,
							true
						);
					}

 
					if (ImGui::Button("Teleport to Aiport Garage", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D airportGarageCoords = { 7434.1f, -2767.39f, 5.93f };

 
						MarkerList.push_back({ airportGarageCoords, XorStr("Aiport Garage") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							airportGarageCoords,
							airportGarageCoords,
							true
						);
					}

 
					if (ImGui::Button("Teleport to CarMeets", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
						Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
						Vector3D CarMeetsCoords = { 4601.32f, -3006.76f, 4.66f };

 
						MarkerList.push_back({ CarMeetsCoords, XorStr("CarMeets") });

 
						Cheat::g_Fivem.TeleportToObject(
							(uint64_t)LocalPlayer,
							LocalPlayer->GetNavigation(),
							LocalPlayer->GetModelInfo(),
							CarMeetsCoords,
							CarMeetsCoords,
							true
						);
					}

					ImGui::Separator();

				}

				ImGui::SetNextWindowPos({ 895, 815 });
				ImGui::SetNextWindowSize({ 200, 60 });
				ImGui::SetNextWindowBgAlpha(0.95f);
				ImGui::Begin(XorStr("canceltp"), NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
				{
					if (g_Options.General.menushade == true) {

						ImVec2 window_pos = ImGui::GetWindowPos();
						ImVec2 window_size = ImGui::GetWindowSize();

						const float shadow_margin = 1.0f;

						ImDrawList* draw_list = ImGui::GetBackgroundDrawList();

						for (int i = 0; i < 2; ++i) {
							float alpha = 50 - (i * 20);
							float margin = shadow_margin + i * 1.0f;
							draw_list->AddRectFilled(
								ImVec2(window_pos.x - margin, window_pos.y - margin),
								ImVec2(window_pos.x + window_size.x + margin, window_pos.y + window_size.y + margin),
								IM_COL32(0, 0, 0, (int)alpha),
								12.0f
							);
						}
					}
					ImGui::Separator();
					if (ImGui::Button("Go back", ImVec2(ImGui::GetContentRegionMax().x - 10, 25)))
					{
						tpmenu = false;
						aftermenu = true;
						g_Options.General.backgroundblack = false;
					}
					ImGui::Separator();
				}
			}
		}

		if (aftermenu == true) {


			ImGui::SetNextWindowSize(ImVec2(805, 500), ImGuiCond_Once);
			ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10, 10));
			ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.05f, 0.05f, 0.05f, 1.00f));
			ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.07f, 0.07f, 0.07f, 1.00f));
			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.f, 1.f, 1.f, 0.6f));
			ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.09f, 0.09f, 0.09f, 0.45f));
			

			if (g_Options.General.nomove == true) {
				ImGui::SetNextWindowPos({ 550, 281 });
			}
			ImGui::SetNextWindowBgAlpha(0.95f);
			if (ImGui::Begin("PvP Menu", &bIsMenuOpen, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBringToFrontOnFocus))
			{
				if (g_Options.General.constellations) {
					ImVec2 window_pos = ImGui::GetWindowPos();
					ImVec2 window_size = ImGui::GetWindowSize();
					static ImVec2 last_area = ImVec2(0, 0);
					if (window_size.x != last_area.x || window_size.y != last_area.y) {
						menuConstellation = MenuConstellation(menuConstellationParticles, window_size);
						last_area = window_size;
					} else {
						menuConstellation.area = window_size;
					}
					menuConstellation.Update(ImGui::GetIO().DeltaTime);
					ImDrawList* win_draw = ImGui::GetWindowDrawList();
					menuConstellation.Render(win_draw, window_pos);
				}

				if (g_Options.General.menushade == true) {

					ImVec2 window_pos = ImGui::GetWindowPos();
					ImVec2 window_size = ImGui::GetWindowSize();

					const float shadow_margin = 1.0f;

					ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
					for (int i = 0; i < 2; ++i) {
						float alpha = 50 - (i * 20);
						float margin = shadow_margin + i * 1.0f;
						draw_list->AddRectFilled(
							ImVec2(window_pos.x - margin, window_pos.y - margin),
							ImVec2(window_pos.x + window_size.x + margin, window_pos.y + window_size.y + margin),
							IM_COL32(0, 0, 0, (int)alpha),
							12.0f
						);
					}
				}
			}

			ImGui::SetCursorPos(ImVec2(375, 0));
			ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "OxB Project");

			if (pvpmenu == true) {

				if (ImGui::BeginTabBar("PvPMenuTabs")) {

					if (ImGui::BeginTabItem("Aimbot")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Aimbot Options");

						ImGui::BeginChild("General", ImVec2(300, 380));
						{
							ImGui::Checkbox("Enable", &g_Options.LegitBot.AimBot.Enabled);

							ImGui::Checkbox("Visible Check", &g_Options.LegitBot.AimBot.VisibleCheck);
							ImGui::Checkbox("Magic Bullet", &g_Options.LegitBot.MagicBullet.Enabled);
							ImGui::Checkbox("Closet In Fov", &g_Options.LegitBot.AimBot.ClosestFov);
							ImGui::Checkbox("Show Fov", &g_Options.Misc.Screen.ShowAimbotFov);
							ImGui::Checkbox("Target in NPC", &g_Options.LegitBot.AimBot.TargetNPC);
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(323, 65));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Aimbot Configuration");
						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("Settings", ImVec2(460, 380));
						{
							static bool keybind_aim_active = false;
							float comboWidth = 110.0f;
							float labelWidth = ImGui::CalcTextSize("Aim Keybind").x;
							float spacing = ImGui::GetStyle().ItemSpacing.x;
							float input_height = ImGui::GetFrameHeight();
							float label_height = ImGui::GetFontSize();
							float align_offset = (input_height - label_height) * 0.5f;
							ImVec2 label_pos = ImGui::GetCursorPos();
							label_pos.y += align_offset;
							ImGui::SetCursorPos(label_pos);
							ImGui::Text("Aim Keybind");
							ImGui::SameLine(0.0f, spacing);

							float input_offset_y = -3.0f;
							ImVec2 input_pos = ImGui::GetCursorPos();
							input_pos.y += input_offset_y;
							ImGui::SetCursorPos(input_pos);
							ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (190.0f - labelWidth - comboWidth - spacing));
							float keybind_rounding = 8.0f;
							ImVec4 keybind_bg = ImVec4(0.06f, 0.06f, 0.06f, 1.0f);
							ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, keybind_rounding);
							ImGui::PushStyleColor(ImGuiCol_FrameBg, keybind_bg);
							ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0,0,0,0));
							ImGui::SetNextItemWidth(comboWidth);

							const char* keyText = keybind_aim_active ? "Press any key..." : (g_Options.LegitBot.AimBot.KeyBind == 0 ? "NONE" : KeyNames[g_Options.LegitBot.AimBot.KeyBind]);
							ImVec2 btn_pos = ImGui::GetCursorScreenPos();
							ImVec2 btn_size = ImVec2(comboWidth, ImGui::GetFrameHeight());
							if (ImGui::Button("##aimkeybind_btn", btn_size)) {
								keybind_aim_active = true;
							}

							ImDrawList* draw_list = ImGui::GetWindowDrawList();
							draw_list->AddRectFilled(btn_pos, ImVec2(btn_pos.x + btn_size.x, btn_pos.y + btn_size.y), ImGui::ColorConvertFloat4ToU32(keybind_bg), keybind_rounding);

							ImVec2 text_size = ImGui::CalcTextSize(keyText);
							ImVec2 text_pos = btn_pos;
							text_pos.x += (btn_size.x - text_size.x) * 0.5f;
							text_pos.y += (btn_size.y - text_size.y) * 0.5f;
							draw_list->AddText(text_pos, IM_COL32(255,255,255,255), keyText);

							if (keybind_aim_active) {
								for (int k = 1; k < 256; ++k) {
									if ((GetAsyncKeyState(k) & 0x8000) && k != 1) {
										g_Options.LegitBot.AimBot.KeyBind = k;
										keybind_aim_active = false;
										break;
									}
								}
								if (ImGui::IsMouseClicked(0) && !ImGui::IsItemHovered()) {
									keybind_aim_active = false;
								}
							}
							ImGui::PopStyleColor(2);
							ImGui::PopStyleVar();
							ImGui::Combo("Hitbox", &g_Options.LegitBot.AimBot.HitBox, "Head\0Neck\0Chest\0");
							ImGui::SliderInt("FOV", &g_Options.LegitBot.AimBot.FOV, 0, 1000, "%dpx");
							ImGui::SliderInt("Max Distance", &g_Options.LegitBot.AimBot.MaxDistance, 0, 600, "%dm");
							static int smoothValue = g_Options.LegitBot.AimBot.SmoothHorizontal;
							if (ImGui::SliderInt("Smooth", &smoothValue, 0, 100, "%d%%")) {
								g_Options.LegitBot.AimBot.SmoothHorizontal = smoothValue;
								g_Options.LegitBot.AimBot.SmoothVertical = smoothValue;
							}
							edited::ColorEdit4(XorStr("Fov Color"), g_Options.Misc.Screen.AimbotFovColor, picker_flags);
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("Silent Aimbot")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Silent Aimbot Options");

						ImGui::BeginChild("General", ImVec2(300, 380));
						{
							ImGui::Checkbox("Enable", &g_Options.LegitBot.SilentAim.Enabled);
							ImGui::Checkbox("Visible Check", &g_Options.LegitBot.SilentAim.VisibleCheck);
							ImGui::Checkbox("Magic Bullet", &g_Options.LegitBot.MagicBullet.Enabled);
							ImGui::Checkbox("Show Fov", &g_Options.Misc.Screen.ShowSilentAimFov);
							ImGui::Checkbox("Target in Npc", &g_Options.LegitBot.SilentAim.ShotNPC);

						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(323, 65));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Silent Aimbot Configuration");
						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("Settings", ImVec2(460, 380));
						{

							static bool keybind_silent_active = false;
							float comboWidth_s = 110.0f;
							float labelWidth_s = ImGui::CalcTextSize("Silent Keybind").x;
							float spacing_s = ImGui::GetStyle().ItemSpacing.x;
							float input_height_s = ImGui::GetFrameHeight();
							float label_height_s = ImGui::GetFontSize();
							float align_offset_s = (input_height_s - label_height_s) * 0.5f;
							ImVec2 label_pos_s = ImGui::GetCursorPos();
							label_pos_s.y += align_offset_s;
							ImGui::SetCursorPos(label_pos_s);
							ImGui::Text("Silent Keybind");
							ImGui::SameLine(0.0f, spacing_s);

							float input_offset_y_s = -3.0f;
							ImVec2 input_pos_s = ImGui::GetCursorPos();
							input_pos_s.y += input_offset_y_s;
							ImGui::SetCursorPos(input_pos_s);
							ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (200.0f - labelWidth_s - comboWidth_s - spacing_s));
							float keybind_rounding_s = 8.0f;
							ImVec4 keybind_bg_s = ImVec4(0.06f, 0.06f, 0.06f, 1.0f);
							ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, keybind_rounding_s);
							ImGui::PushStyleColor(ImGuiCol_FrameBg, keybind_bg_s);
							ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0,0,0,0));
							ImGui::SetNextItemWidth(comboWidth_s);
							const char* keyText_s = keybind_silent_active ? "Press any key..." : (g_Options.LegitBot.SilentAim.KeyBind == 0 ? "NONE" : KeyNames[g_Options.LegitBot.SilentAim.KeyBind]);
							ImVec2 btn_pos_s = ImGui::GetCursorScreenPos();
							ImVec2 btn_size_s = ImVec2(comboWidth_s, ImGui::GetFrameHeight());
							if (ImGui::Button("##silentkeybind_btn", btn_size_s)) {
								keybind_silent_active = true;
							}
							ImDrawList* draw_list_s = ImGui::GetWindowDrawList();
							draw_list_s->AddRectFilled(btn_pos_s, ImVec2(btn_pos_s.x + btn_size_s.x, btn_pos_s.y + btn_size_s.y), ImGui::ColorConvertFloat4ToU32(keybind_bg_s), keybind_rounding_s);
							ImVec2 text_size_s = ImGui::CalcTextSize(keyText_s);
							ImVec2 text_pos_s = btn_pos_s;
							text_pos_s.x += (btn_size_s.x - text_size_s.x) * 0.5f;
							text_pos_s.y += (btn_size_s.y - text_size_s.y) * 0.5f;
							draw_list_s->AddText(text_pos_s, IM_COL32(255,255,255,255), keyText_s);
							if (keybind_silent_active) {
								for (int k = 1; k < 256; ++k) {
									if ((GetAsyncKeyState(k) & 0x8000) && k != 1) {
										g_Options.LegitBot.SilentAim.KeyBind = k;
										keybind_silent_active = false;
										break;
									}
								}
								if (ImGui::IsMouseClicked(0) && !ImGui::IsItemHovered()) {
									keybind_silent_active = false;
								}
							}
							ImGui::PopStyleColor(2);
							ImGui::PopStyleVar();
							ImGui::Combo("Hitbox", &g_Options.LegitBot.SilentAim.HitBox, "Head\0Neck\0Chest\0");
							ImGui::SliderInt("Field Of Size", &g_Options.LegitBot.SilentAim.Fov, 0, 1000, "%dpx");
							ImGui::SliderInt("Max Distance", &g_Options.LegitBot.SilentAim.MaxDistance, 0, 600, "%dm");
							edited::ColorEdit4(XorStr("Fov Color"), g_Options.Misc.Screen.SilentFovColor, picker_flags);
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}


					if (ImGui::BeginTabItem("Dual Aimbot")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Dual Aimbot Options");

						ImGui::BeginChild("General", ImVec2(300, 380));
						{

							if (ImGui::Checkbox(XorStr("Enable (Silent aimbot & Aimbot)"), &g_Options.LegitBot.AimBot.dual_aimbot)) {
								if (g_Options.LegitBot.AimBot.dual_aimbot) {

									g_Options.LegitBot.SilentAim.Enabled = true;
									g_Options.LegitBot.AimBot.Enabled = true;

									g_Options.LegitBot.SilentAim.MaxDistance = g_Options.LegitBot.AimBot.MaxDistance;
									g_Options.LegitBot.SilentAim.Fov = g_Options.LegitBot.AimBot.FOV;
									g_Options.LegitBot.SilentAim.KeyBind = g_Options.LegitBot.AimBot.KeyBind;
									g_Options.LegitBot.SilentAim.HitBox = g_Options.LegitBot.AimBot.HitBox;
								}
								else {

									g_Options.LegitBot.SilentAim.Enabled = false;
									g_Options.LegitBot.AimBot.Enabled = false;
								}
							}

							ImGui::Checkbox("Visible Check", &g_Options.LegitBot.AimBot.VisibleCheck);
							{
								g_Options.LegitBot.SilentAim.VisibleCheck = g_Options.LegitBot.AimBot.VisibleCheck;
							}

							ImGui::Checkbox("Magic Bullet", &g_Options.LegitBot.MagicBullet.Enabled);

							ImGui::Checkbox("Show Fov", &g_Options.Misc.Screen.ShowAimbotFov);

							ImGui::Checkbox("Closet In Fov", &g_Options.LegitBot.AimBot.ClosestFov);

							ImGui::Checkbox("Target in NPC", &g_Options.LegitBot.AimBot.TargetNPC);
							{
								g_Options.LegitBot.SilentAim.ShotNPC = g_Options.LegitBot.AimBot.TargetNPC;
							}
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(323, 65));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Dual Aimbot Configuration");
						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("Settings", ImVec2(460, 380));
						{
							static bool keybind_dual_active = false;
							float comboWidth_d = 110.0f;
							float labelWidth_d = ImGui::CalcTextSize("Dual Keybind").x;
							float spacing_d = ImGui::GetStyle().ItemSpacing.x;
							float input_height_d = ImGui::GetFrameHeight();
							float label_height_d = ImGui::GetFontSize();
							float align_offset_d = (input_height_d - label_height_d) * 0.5f;
							ImVec2 label_pos_d = ImGui::GetCursorPos();
							label_pos_d.y += align_offset_d;
							ImGui::SetCursorPos(label_pos_d);
							ImGui::Text("Dual Keybind");
							ImGui::SameLine(0.0f, spacing_d);
							float input_offset_y_d = -3.0f;
							ImVec2 input_pos_d = ImGui::GetCursorPos();
							input_pos_d.y += input_offset_y_d;
							ImGui::SetCursorPos(input_pos_d);
							ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (190.0f - labelWidth_d - comboWidth_d - spacing_d));
							float keybind_rounding_d = 8.0f;
							ImVec4 keybind_bg_d = ImVec4(0.06f, 0.06f, 0.06f, 1.0f);
							ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, keybind_rounding_d);
							ImGui::PushStyleColor(ImGuiCol_FrameBg, keybind_bg_d);
							ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0,0,0,0));
							ImGui::SetNextItemWidth(comboWidth_d);
							const char* keyText_d = keybind_dual_active ? "Press any key..." : (g_Options.LegitBot.AimBot.KeyBind == 0 ? "NONE" : KeyNames[g_Options.LegitBot.AimBot.KeyBind]);
							ImVec2 btn_pos_d = ImGui::GetCursorScreenPos();
							ImVec2 btn_size_d = ImVec2(comboWidth_d, ImGui::GetFrameHeight());
							if (ImGui::Button("##dualkeybind_btn", btn_size_d)) {
								keybind_dual_active = true;
							}
							ImDrawList* draw_list_d = ImGui::GetWindowDrawList();
							draw_list_d->AddRectFilled(btn_pos_d, ImVec2(btn_pos_d.x + btn_size_d.x, btn_pos_d.y + btn_size_d.y), ImGui::ColorConvertFloat4ToU32(keybind_bg_d), keybind_rounding_d);
							ImVec2 text_size_d = ImGui::CalcTextSize(keyText_d);
							ImVec2 text_pos_d = btn_pos_d;
							text_pos_d.x += (btn_size_d.x - text_size_d.x) * 0.5f;
							text_pos_d.y += (btn_size_d.y - text_size_d.y) * 0.5f;
							draw_list_d->AddText(text_pos_d, IM_COL32(255,255,255,255), keyText_d);
							if (keybind_dual_active) {
								for (int k = 1; k < 256; ++k) {
									if ((GetAsyncKeyState(k) & 0x8000) && k != 1) {
										g_Options.LegitBot.AimBot.KeyBind = k;
										g_Options.LegitBot.SilentAim.KeyBind = k;
										keybind_dual_active = false;
										break;
									}
								}
								if (ImGui::IsMouseClicked(0) && !ImGui::IsItemHovered()) {
									keybind_dual_active = false;
								}
							}
							ImGui::PopStyleColor(2);
							ImGui::PopStyleVar();

							if (ImGui::Combo("Dual Hitbox", &g_Options.LegitBot.AimBot.HitBox, "Head\0Neck\0Chest\0")) {
								g_Options.LegitBot.SilentAim.HitBox = g_Options.LegitBot.AimBot.HitBox;
							}

							if (ImGui::SliderInt("Dual FOV", &g_Options.LegitBot.AimBot.FOV, 0, 1000, "%dpx")) {
								g_Options.LegitBot.SilentAim.Fov = g_Options.LegitBot.AimBot.FOV;
							}

							if (ImGui::SliderInt("Max Distance", &g_Options.LegitBot.AimBot.MaxDistance, 0, 600, "%dm")) {
								g_Options.LegitBot.SilentAim.MaxDistance = g_Options.LegitBot.AimBot.MaxDistance;
							}

							static int smoothValue = g_Options.LegitBot.AimBot.SmoothHorizontal;
							if (ImGui::SliderInt("Smooth", &smoothValue, 0, 100, "%d%%")) {
								g_Options.LegitBot.AimBot.SmoothHorizontal = smoothValue;
								g_Options.LegitBot.AimBot.SmoothVertical = smoothValue;
							}

							edited::ColorEdit4(XorStr("Fov Color"), g_Options.Misc.Screen.AimbotFovColor, picker_flags);
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("TriggerBot")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "TriggerBot Options");

						ImGui::BeginChild("Triggerbot", ImVec2(300, 380));
						{
							ImGui::Checkbox("Enabled", &g_Options.LegitBot.Trigger.Enabled);
							ImGui::Checkbox("Shot NPC", &g_Options.LegitBot.Trigger.ShotNPC);
							ImGui::Checkbox("Visible Check", &g_Options.LegitBot.Trigger.VisibleCheck);
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(323, 65));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "TriggerBot Configuration");
						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("Trigger Settings", ImVec2(460, 380));
						{
							static bool keybind_trigger_active = false;
							float comboWidth_t = 110.0f;
							float labelWidth_t = ImGui::CalcTextSize("TriggerBot Keybind").x;
							float spacing_t = ImGui::GetStyle().ItemSpacing.x;
							float input_height_t = ImGui::GetFrameHeight();
							float label_height_t = ImGui::GetFontSize();
							float align_offset_t = (input_height_t - label_height_t) * 0.5f;
							ImVec2 label_pos_t = ImGui::GetCursorPos();
							label_pos_t.y += align_offset_t;
							ImGui::SetCursorPos(label_pos_t);
							ImGui::Text("TriggerBot Keybind");
							ImGui::SameLine(0.0f, spacing_t);
							float input_offset_y_t = -3.0f;
							ImVec2 input_pos_t = ImGui::GetCursorPos();
							input_pos_t.y += input_offset_y_t;
							ImGui::SetCursorPos(input_pos_t);
							ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (220.0f - labelWidth_t - comboWidth_t - spacing_t));
							float keybind_rounding_t = 8.0f;
							ImVec4 keybind_bg_t = ImVec4(0.06f, 0.06f, 0.06f, 1.0f);
							ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, keybind_rounding_t);
							ImGui::PushStyleColor(ImGuiCol_FrameBg, keybind_bg_t);
							ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0,0,0,0));
							ImGui::SetNextItemWidth(comboWidth_t);
							const char* keyText_t = keybind_trigger_active ? "Press any key..." : (g_Options.LegitBot.Trigger.KeyBind == 0 ? "NONE" : KeyNames[g_Options.LegitBot.Trigger.KeyBind]);
							ImVec2 btn_pos_t = ImGui::GetCursorScreenPos();
							ImVec2 btn_size_t = ImVec2(comboWidth_t, ImGui::GetFrameHeight());
							if (ImGui::Button("##triggerkeybind_btn", btn_size_t)) {
								keybind_trigger_active = true;
							}
							ImDrawList* draw_list_t = ImGui::GetWindowDrawList();
							draw_list_t->AddRectFilled(btn_pos_t, ImVec2(btn_pos_t.x + btn_size_t.x, btn_pos_t.y + btn_size_t.y), ImGui::ColorConvertFloat4ToU32(keybind_bg_t), keybind_rounding_t);
							ImVec2 text_size_t = ImGui::CalcTextSize(keyText_t);
							ImVec2 text_pos_t = btn_pos_t;
							text_pos_t.x += (btn_size_t.x - text_size_t.x) * 0.5f;
							text_pos_t.y += (btn_size_t.y - text_size_t.y) * 0.5f;
							draw_list_t->AddText(text_pos_t, IM_COL32(255,255,255,255), keyText_t);
							if (keybind_trigger_active) {
								for (int k = 1; k < 256; ++k) {
									if ((GetAsyncKeyState(k) & 0x8000) && k != 1) {
										g_Options.LegitBot.Trigger.KeyBind = k;
										keybind_trigger_active = false;
										break;
									}
								}
								if (ImGui::IsMouseClicked(0) && !ImGui::IsItemHovered()) {
									keybind_trigger_active = false;
								}
							}
							ImGui::PopStyleColor(2);
							ImGui::PopStyleVar();
							ImGui::SliderInt("Max Distance", &g_Options.LegitBot.Trigger.MaxDistance, 0, 600, "%dm");
							ImGui::SliderInt("Reaction Time", &g_Options.LegitBot.Trigger.ReactionTime, 0, 300, "%dms");
						}
						ImGui::EndChild();


						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("ESP")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Player ESP Options");

						ImGui::BeginChild("Visuals", ImVec2(300, 380));
						{
							ImGui::Checkbox("Show Box", &g_Options.Visuals.ESP.Players.Box);
							ImGui::Checkbox("Show MiniMap", &g_Options.Visuals.ESP.Players.Minimap);
							ImGui::Checkbox("Show Skeleton", &g_Options.Visuals.ESP.Players.Skeleton);
							ImGui::Checkbox("Show Nametag", &g_Options.Visuals.ESP.Players.Name);
							ImGui::Checkbox("Show HealthBar", &g_Options.Visuals.ESP.Players.HealthBar);
							ImGui::Checkbox("Show ArmorBar", &g_Options.Visuals.ESP.Players.ArmorBar);
							ImGui::Checkbox("Show Weapon Name", &g_Options.Visuals.ESP.Players.WeaponName);
							ImGui::Checkbox("Show Distance", &g_Options.Visuals.ESP.Players.Distance);
							ImGui::Checkbox("Show Snaplines", &g_Options.Visuals.ESP.Players.SnapLines);
							ImGui::Checkbox("Show Crosshair", &g_Options.Misc.Screen.crosshairn);
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Color Player ESP");
							edited::ColorEdit4(("Friend Skeleton Color"), g_Options.Visuals.ESP.Players.FriendSkeletonColor, picker_flags);
							edited::ColorEdit4(XorStr("Text Colors"), g_Options.Visuals.ESP.Players.TextColor, picker_flags);

						}
						ImGui::EndChild();

						float smallWidth = 120.0f;

						ImGui::SetCursorPos(ImVec2(323, 65));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "ESP Configuration");
						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("Settings", ImVec2(460, 380));
						{
							ImGui::Checkbox("Enable ", &g_Options.Visuals.ESP.Players.Enabled);
							{
								ImGui::SliderInt("Esp Distance", &g_Options.Visuals.ESP.Players.RenderDistance, 0, 600, "%dm");
							};
							ImGui::Checkbox("Enable Self", &g_Options.Visuals.ESP.Players.ShowLocalPlayer);
							ImGui::Checkbox("Visible Only", &g_Options.Visuals.ESP.Players.VisibleOnly);
							ImGui::Checkbox("Show NPC", &g_Options.Visuals.ESP.Players.ShowNPCs);

							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Vehicles ESP Configuration");
							ImGui::Checkbox("Enable Vehicle ESP", &g_Options.Visuals.ESP.Vehicles.Enabled);
							ImGui::Checkbox("View Distance", &g_Options.Visuals.ESP.Vehicles.Distance);
							ImGui::Checkbox("Vehicle Name", &g_Options.Visuals.ESP.Vehicles.Model);
							ImGui::Checkbox("Vehicles Markers", &g_Options.Visuals.ESP.Vehicles.Marker);
							ImGui::Checkbox("Vehicles Doors", &g_Options.Visuals.ESP.Vehicles.Door);
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Color Vehicle ESP");
							if (edited::ColorEdit4(XorStr("ESP Vehicle Color"), g_Options.Visuals.ESP.Vehicles.MarkerColor, picker_flags)) {
 
								for (int i = 0; i < 4; ++i) {
									g_Options.Visuals.ESP.Vehicles.TextColor[i] = g_Options.Visuals.ESP.Vehicles.MarkerColor[i];
								}
							}
						}
						ImGui::EndChild();


						ImGui::EndTabItem();
					}

 
					if (ImGui::BeginTabItem("Misc")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Misc Options");

						ImGui::BeginChild("miscoptions", ImVec2(300, 380));
						{
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Player Options");

							ImGui::Columns(2, "PlayerOptionsColumns", false);
							ImGui::SetColumnWidth(0, 150);

							ImGui::Checkbox(("God Mode"), &g_Options.Misc.Exploits.LocalPlayer.godmode);

							ImGui::Checkbox(("SemiGod Mode"), &g_Options.Misc.Exploits.LocalPlayer.SemiGod);

							ImGui::Checkbox("AntiHeadshot", &g_Options.Misc.Exploits.LocalPlayer.antihs);

							ImGui::Checkbox(("Tiny Player"), &g_Options.Misc.Exploits.LocalPlayer.shrink);

							ImGui::Checkbox(("Super Jump"), &g_Options.Misc.Exploits.LocalPlayer.superjump);
							{
								g_Options.Misc.Exploits.LocalPlayer.beastmode;
							}

							ImGui::Checkbox(("Beast Jump"), &g_Options.Misc.Exploits.LocalPlayer.beastjump);
							{
								g_Options.Misc.Exploits.LocalPlayer.beastmode;
							}

							/*
							ImGui::Checkbox(("Beast Mode"), &g_Options.Misc.Exploits.LocalPlayer.beastmode);
							*/

 
							bool infiniteCombatRoll = g_Options.Misc.Exploits.LocalPlayer.InfiniteCombatRoll;
							if (ImGui::Checkbox("Infinite Ragdoll", &infiniteCombatRoll))
							{
 
								g_Options.Misc.Exploits.LocalPlayer.InfiniteCombatRoll = infiniteCombatRoll;

 
								Cheat::Exploits::SetInfiniteCombatRoll(infiniteCombatRoll);
							}

							ImGui::NextColumn();

							ImGui::Checkbox(("One Punch"), &g_Options.Misc.Exploits.LocalPlayer.onepunch);

							ImGui::Checkbox(("Explosive Punch"), &g_Options.Misc.Exploits.LocalPlayer.explomeele);

							ImGui::Checkbox(("Invisible"), &g_Options.Misc.Exploits.LocalPlayer.Invisible);

							ImGui::Checkbox(("Steal Car"), &g_Options.Misc.Exploits.LocalPlayer.stealcar);

							ImGui::Checkbox(("Seat Belt"), &g_Options.Misc.Exploits.LocalPlayer.seatbelt);

							ImGui::Checkbox(("No Collision"), &g_Options.Misc.Exploits.LocalPlayer.nocollision);

							ImGui::Checkbox(("No Ragdoll"), &g_Options.Misc.Exploits.LocalPlayer.noragdoll);

							ImGui::Columns(1);

							ImGui::Spacing();
							ImGui::Separator();

							if (ImGui::Button("Give health", ImVec2(ImGui::GetContentRegionMax().x - 10, 25)))
							{
								g_Options.Misc.Exploits.LocalPlayer.revive = true;
							};

							if (ImGui::Button("Give Armor", ImVec2(ImGui::GetContentRegionMax().x - 10, 25)))
							{
								g_Options.Misc.Exploits.LocalPlayer.armor = true;
							};
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(323, 65));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Player Configuration");
						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("miscoptions2", ImVec2(460, 380));
						{
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Player FOV");
							ImGui::Checkbox(("Enable Camera FOV"), &g_Options.Misc.Exploits.LocalPlayer.overridecamdistance);
							ImGui::SliderFloat(("FOV Distance"), &g_Options.Misc.Exploits.LocalPlayer.camdistance, 1.f, 100.f, "%.1f");
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Player Configuration");
							ImGui::SliderFloat(("Player Speed"), &g_Options.Misc.Exploits.LocalPlayer.speedwalkvalue, 0.5f, 3.f, "%.1f");
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

 
					if (ImGui::BeginTabItem("Settings")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Configuration");


						ImGui::BeginChild("userconfig", ImVec2(300, 380));
						{
							ImGui::SetCursorPos(ImVec2(10, 4));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "KeyBinds Configuration");

							ImGui::Combo("Health Key", &g_Options.General.HealthKey, KeyNames, 166);
							ImGui::Combo("Armor Key", &g_Options.General.ArmorKey, KeyNames, 166);
							ImGui::Combo("Kill Key", &g_Options.General.KillKey, KeyNames, 166);

 
							ImGui::Spacing();
							ImGui::Separator();

							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Open Development Menu");
 
							if (ImGui::Button("Change Menu", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
								trollmenu = true;
								pvpmenu = false;
							}

 
							ImGui::Spacing();
							ImGui::Separator();

							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Configuration by Clipboard");

 
							if (ImGui::Button("Import by Clipboard", ImVec2(ImGui::GetContentRegionAvail().x - 10, 25))) {
								ConfigManager.ImportFromClipboard();
							}
 
							if (ImGui::Button("Export To Clipboard", ImVec2(ImGui::GetContentRegionAvail().x - 10, 25))) {
								ConfigManager.ExportToClipboard();
							}

						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("menusettings", ImVec2(460, 380));
						{
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "More options");

							ImGui::Combo("Menu Key", &g_Options.General.MenuKey, KeyNames, 166);
							ImGui::Combo("PanicKey", &g_Options.General.PanicKey, KeyNames, 166);

							ImGui::Checkbox("Capture Bypass", &g_Options.General.CaptureBypass);
							ImGui::SameLine();
							ImGui::Checkbox("Streamproof", &g_Options.General.streamode);
							ImGui::SameLine();
							ImGui::Checkbox("FPS", &g_Options.General.menufpsenabled);
							ImGui::SameLine();
							ImGui::Checkbox("Menu shadow", &g_Options.General.menushade);
							ImGui::Checkbox("Particles", &g_Options.General.dotsenabled);
							ImGui::Checkbox("Background", &g_Options.General.backgroundblack);
							ImGui::SameLine();
							ImGui::Checkbox("Disable Move", &g_Options.General.nomove);
							ImGui::SameLine();
							if (ImGui::Button("Unload", ImVec2(ImGui::GetContentRegionAvail().x - 10, 25))) {
								g_Options.General.ShutDown = true;
								ExitProcess(0);
							}

 
							if (GetAsyncKeyState(g_Options.General.PanicKey) & 0x8000) {
 
								g_Options.General.ShutDown = true;
								ExitProcess(0);
							}

 
							if (!fs::exists("config_directory")) {
								std::cout << "La carpeta 'config_directory' no existe. Creándola..." << std::endl;
								fs::create_directory("config_directory");
							}

 
							std::ofstream file("config_directory/Default.cfg");
							if (file.is_open()) {
								std::cout << "Archivo Default.cfg creado correctamente." << std::endl;

 
								file << R"(c3RwczVtLSBbeyJOYW1lIjoiYWJ0X2VuYWJsZWQiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiYWJ0X2Nsc3RzZm92IiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6ImFidF9rZXkiLCJ0eXBlIjoiaW50IiwidmFsdWUiOjB9LHsiTmFtZSI6ImFidF90YXJnZXRucGMiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiYWJ0X3Zpc2NoZWNrIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6ImFidF9oaXRib3giLCJ0eXBlIjoiaW50IiwidmFsdWUiOjB9LHsiTmFtZSI6ImFidF9tYXhkaXN0YW5jZSIsInR5cGUiOiJpbnQiLCJ2YWx1ZSI6MjUwfSx7Ik5hbWUiOiJhYnRfZm92IiwidHlwZSI6ImludCIsInZhbHVlIjoxMH0seyJOYW1lIjoiYWJ0X3Ntb290aHZlcnRpY2FsIiwidHlwZSI6ImludCIsInZhbHVlIjo4MH0seyJOYW1lIjoiYWJ0X3Ntb290aGhvcml6b250YWwiLCJ0eXBlIjoiaW50IiwidmFsdWUiOjgwfSx7Ik5hbWUiOiJhaW1ib3RfZHVhbF9haW1ib3QiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoidHJnZ19lbmFibGVkIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6InRyZ2dfa2JpbmYiLCJ0eXBlIjoiaW50IiwidmFsdWUiOjB9LHsiTmFtZSI6InRyZ2dfc2hvdG5wYyIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJ0cmdnX2Jpc2NoZWNsIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6InRyZ2dfbWF4ZGlzIiwidHlwZSI6ImludCIsInZhbHVlIjoyNTB9LHsiTmFtZSI6InRyZ2dfdHJlYWN0b2lvbmRpdG1lIiwidHlwZSI6ImludCIsInZhbHVlIjowfSx7Ik5hbWUiOiJzbHRfZW5hYmxlZCIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJtYWdpY2J1bGxldCIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJzbHRfY2xzdHNmb3YiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoic2x0X2ZvdiIsInR5cGUiOiJpbnQiLCJ2YWx1ZSI6MTB9LHsiTmFtZSI6InNsdF9rYmluZCIsInR5cGUiOiJpbnQiLCJ2YWx1ZSI6MH0seyJOYW1lIjoic2x0X3Nob3RucGMiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoic2x0X3Zpc2NoZWNrIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6InNsdF9tYXhkaXN0IiwidHlwZSI6ImludCIsInZhbHVlIjoyNTB9LHsiTmFtZSI6InNsdF9oaXRuYm9jIiwidHlwZSI6ImludCIsInZhbHVlIjowfSx7Ik5hbWUiOiJlc3BfcGxheWVyX2VuYWJsZWQiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjp0cnVlfSx7Ik5hbWUiOiJlc3BfcGxheWVyX3Nqb3dsb2NhbHBsYXllciIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJlc3BfcGxheWVyX3Nob3ducGNzIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6ImVzcF9wbGF5ZXJfdmlzb25seSIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJlc3BfcGxheWVyX3JlbmRlcmRpc3QiLCJ0eXBlIjoiaW50IiwidmFsdWUiOjI1MH0seyJOYW1lIjoiZXNwX3BsYXllcl9ib3giLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiZXNwX3BsYXllcl9za2VsIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6dHJ1ZX0seyJOYW1lIjoiZXNwX3BsYXllcl9uYW1lIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6dHJ1ZX0seyJOYW1lIjoiZXNwX3BsYXllcl9oZWFsdGgiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjp0cnVlfSx7Ik5hbWUiOiJlc3BfcGxheWVyX2FybWJhciIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJlc3BfcGxheWVyX3dlYXBvbmFubWUiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiZXNwX3BsYXllcl9kaXN0YW5jZSIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJlc3BfcGxheWVyX3NuYXBsaW5lcyIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19mcmVpbmRza2VsY28wIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjAuMH0seyJOYW1lIjoiZXNwX3BsYXllcnNfZnJlaW5kc2tlbGNvMSIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX2ZyZWluZHNrZWxjbzIiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MC4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19mcmVpbmRza2VsY28zIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXNwX3BsYXllcnNfdGV4dGNvMCIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX3RleHRjbzEiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc190ZXh0Y28yIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXNwX3BsYXllcnNfdGV4dGNvMyIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX2JveGNvMCIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX2JveGNvMSIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX2JveGNvMiIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX2JveGNvMyIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX3NqZWxjbzAiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19zamVsY28xIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXNwX3BsYXllcnNfc2plbGNvMiIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX3NqZWxjbzMiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19oZWF0bGhiYXJjbzAiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MC4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19oZWF0bGhiYXJjbzEiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19oZWF0bGhiYXJjbzIiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MC4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19oZWF0bGhiYXJjbzMiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19hcm1vcmNvMCIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjowLjEwMDAwMDAwMTQ5MDExNjEyfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19hcm1vcmNvMSIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjowLjEwMDAwMDAwMTQ5MDExNjEyfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19hcm1vcmNvMiIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX2FybW9yY28zIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXNwX3BsYXllcnNfc25hcGxpbmVjbzAiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfcGxheWVyc19zbmFwbGluZWNvMSIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF9wbGF5ZXJzX3NuYXBsaW5lY28yIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXNwX3BsYXllcnNfc25hcGxpbmVjbzMiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfdmVoaWNsZXNfZW5hYmxlZCIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJlc3BfdmVoaWNsZXNfaWdub3Jlb2NjcGllZCIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJlc3BfdmVoaWNsZXNfZGlzdGFuY2UiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjp0cnVlfSx7Ik5hbWUiOiJlc3BfdmVoaWNsZXNfbW9kZWwiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjp0cnVlfSx7Ik5hbWUiOiJlc3BfdmVoaWNsZXNfdGV4dGNvMCIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF92ZWhpY2xlc190ZXh0Y28xIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXNwX3ZlaGljbGVzX3RleHRjbzIiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfdmVoaWNsZXNfdGV4dGNvMyIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF92ZWhpY2xlc19tYXJrZXJjbzAiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJlc3BfdmVoaWNsZXNfbWFya2VyY28xIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXNwX3ZlaGljbGVzX21hcmtlcmNvMiIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6ImVzcF92ZWhpY2xlc19tYXJrZXJjbzMiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJtaXNjX3NjcmVlbl9zaG93YWJ0Zm92IiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6Im1pc2Nfc2NyZWVuX3Nob3dzbGl0Zm92IiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6Im1pc2Nfc2NyZWVuX2FidGZvdmNvbDAiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJtaXNjX3NjcmVlbl9hYnRmb3Zjb2wxIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoibWlzY19zY3JlZW5fYWJ0Zm92Y29sMiIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6Im1pc2Nfc2NyZWVuX2FidGZvdmNvbDMiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJtaXNjX3NjcmVlbl9zbHRmb3Zjb2wwIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoibWlzY19zY3JlZW5fc2x0Zm92Y29sMSIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjoxLjB9LHsiTmFtZSI6Im1pc2Nfc2NyZWVuX3NsdGZvdmNvbDIiLCJ0eXBlIjoiZmxvYXQiLCJ2YWx1ZSI6MS4wfSx7Ik5hbWUiOiJtaXNjX3NjcmVlbl9zbHRmb3Zjb2wzIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEuMH0seyJOYW1lIjoiZXhwbGl0X2xvY2FscGxfaW52ZW5jaWJsZWJpbmQiLCJ0eXBlIjoiaW50IiwidmFsdWUiOjB9LHsiTmFtZSI6ImV4cGxpdF9sb2NhbHBsX2dvZG1vZGUiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiZXhwbGl0X2xvY2FscGxfc2VtaWdvZG1vZGUiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiZXhwbGl0X2xvY2FscGxfbm9jbGlwIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6ZmFsc2V9LHsiTmFtZSI6ImV4cGxpdF9sb2NhbHBsX25vY2xpcGtleSIsInR5cGUiOiJpbnQiLCJ2YWx1ZSI6MH0seyJOYW1lIjoiZXhwbGl0X2xvY2FscGxfbm9jbGlwc3BkIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEwLjB9LHsiTmFtZSI6ImV4cGxpdF9sb2NhbHBsX2ZyZWVjYW0iLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiZXhwbGl0X2xvY2FscGxfZnJlZWNhbWtleSIsInR5cGUiOiJpbnQiLCJ2YWx1ZSI6MH0seyJOYW1lIjoiZXhwbGl0X2xvY2FscGxfZnJlZWNhbXNwZWVkc3BkIiwidHlwZSI6ImZsb2F0IiwidmFsdWUiOjEwLjB9LHsiTmFtZSI6ImV4cGxpdF92ZWhfbW9kbWludHJhY3QiLCJ0eXBlIjoiYm9vbCIsInZhbHVlIjpmYWxzZX0seyJOYW1lIjoiZXhwbGl0X3ZlaF9taW50YWZ0dmFsdSIsInR5cGUiOiJmbG9hdCIsInZhbHVlIjowLjB9LHsiTmFtZSI6ImV4cGxpdF93ZWFwb25fcmVtdnJlY29pbCIsInR5cGUiOiJib29sIiwidmFsdWUiOmZhbHNlfSx7Ik5hbWUiOiJnZW5lcmFsX21lbmtleSIsInR5cGUiOiJpbnQiLCJ2YWx1ZSI6NDV9LHsiTmFtZSI6ImdlbmVyYWxfY2FwYnlwYXNzIiwidHlwZSI6ImJvb2wiLCJ2YWx1ZSI6dHJ1ZX0seyJOYW1lIjoiZ2VuZXJhbF9oZWFsdGhrZXkiLCJ0eXBlIjoiaW50IiwidmFsdWUiOjQ5fSx7Ik5hbWUiOiJnZW5lcmFsX2FybW9ya2V5IiwidHlwZSI6ImludCIsInZhbHVlIjo1MH0seyJOYW1lIjoiZ2VuZXJhbF90aHJlYWRkZWxheSIsInR5cGUiOiJpbnQiLCJ2YWx1ZSI6MH1d)";

								file.close();
							}


							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Configuration by File");

							static int selected_cfg = -1;
							static std::vector<std::string> cfg_list;

 
							auto RefreshConfigList = []() {
								cfg_list.clear();
								if (fs::exists("config_directory")) {
									for (const auto& entry : fs::directory_iterator("config_directory")) {
										if (entry.is_regular_file() && entry.path().extension() == ".cfg") {
											cfg_list.push_back(entry.path().stem().string());
										}
									}
								}
								};
							RefreshConfigList();

							if (ImGui::BeginListBox("##ConfigList", ImVec2(360, 150)))
							{
								ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10, 10));
								ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 5));

								if (!fs::exists("config_directory"))
								{
									ImGui::Dummy(ImVec2(0.0f, 5.0f));
									ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "There is no config_directory folder");
								}
								else if (cfg_list.empty())
								{
									ImGui::Dummy(ImVec2(0.0f, 5.0f));
									ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "No configurations created");
								}
								else
								{
									ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 1);
									for (uint32_t i = 0; i < cfg_list.size(); i++)
									{
										auto& it = cfg_list.at(i);
										ImGui::PushID(i);
										bool selected = (selected_cfg == i);
										if (ImGui::Selectable(it.c_str(), &selected, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowDoubleClick))
										{
											selected_cfg = i;
										}
										if (selected)
										{
											ImGui::SetItemDefaultFocus();
										}
										ImGui::Separator();
										ImGui::PopID();
									}
								}

								ImGui::PopStyleVar(2);
								ImGui::EndListBox();
							}

 
							if (ImGui::Button("Save Config"))
							{
								std::string baseName = "Config";
								if (selected_cfg >= 0 && selected_cfg < cfg_list.size())
								{
									baseName = cfg_list[selected_cfg];
									if (baseName.empty())
										baseName = "Config";
								}
								ConfigManager.ExportToFile(baseName);
								std::cout << "Configuración exportada con base en: " << baseName << std::endl;
								RefreshConfigList();
							}

 
							if (!cfg_list.empty())
							{
								ImGui::SameLine();

								if (ImGui::Button("Load Config"))
								{
									if (selected_cfg >= 0 && selected_cfg < cfg_list.size())
									{
										std::string fileName = cfg_list[selected_cfg] + ".cfg";
										std::string filePath = "config_directory/" + fileName;
										ConfigManager.ImportFromFile(filePath);
										std::cout << "Configuración cargada: " << fileName << std::endl;
									}
								}
								ImGui::SameLine();

 
								if (ImGui::Button("Remove Config"))
								{
									if (selected_cfg >= 0 && selected_cfg < cfg_list.size())
									{
										std::string fileName = cfg_list[selected_cfg] + ".cfg";
										std::string filePath = "config_directory/" + fileName;

										if (std::filesystem::remove(filePath))
										{
											std::cout << "Configuración eliminada: " << fileName << std::endl;
											RefreshConfigList();
											if (cfg_list.empty())
												selected_cfg = -1;
											else if (selected_cfg >= cfg_list.size())
												selected_cfg = static_cast<int>(cfg_list.size()) - 1;
										}
										else
										{
											std::cerr << "Error al eliminar la configuración: " << fileName << std::endl;
										}
									}
								}
							}

							if (g_Options.General.streamode)
							{
								HWND hWnd = GetActiveWindow();
								DWORD e = GetLastError();
								SetWindowDisplayAffinity(hWnd, WDA_EXCLUDEFROMCAPTURE);
							}
							else
							{
								HWND hWnd = GetActiveWindow();
								DWORD e = GetLastError();
								SetWindowDisplayAffinity(hWnd, WDA_NONE);
							}

						}
						ImGui::EndChild();
						ImGui::EndTabItem();
					}

 
					ImGui::PopStyleVar(3);
					ImGui::PopStyleColor();
				}
			}

			if (trollmenu == true) {

				if (g_Options.General.streamode)
				{
					HWND hWnd = GetActiveWindow();
					DWORD e = GetLastError();
					SetWindowDisplayAffinity(hWnd, WDA_EXCLUDEFROMCAPTURE);
				}
				else
				{
					HWND hWnd = GetActiveWindow();
					DWORD e = GetLastError();
					SetWindowDisplayAffinity(hWnd, WDA_NONE);
				}

				if (ImGui::BeginTabBar("TrollMenuTabs")) {

 
					if (ImGui::BeginTabItem("Main")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Main Options");

						ImGui::BeginChild("Player", ImVec2(300, 380));
						{
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Weapons Options");

							ImGui::Checkbox("Remove Recoil", &g_Options.Misc.Exploits.Weapon.RemoveRecoil);
							ImGui::Checkbox("No Spread", &g_Options.Misc.Exploits.Weapon.nospread);
							ImGui::Checkbox("Fast Reload", &g_Options.Misc.Exploits.Weapon.fastreload);
							ImGui::Checkbox("Double Shoot", &g_Options.Misc.Exploits.Weapon.doubleshoot);
							ImGui::Checkbox("Fire Ammo", &g_Options.Misc.Exploits.Weapon.fireammo);
							ImGui::Checkbox("Explosive Ammo", &g_Options.Misc.Exploits.Weapon.explosiveammo);
							ImGui::Checkbox("Infinite Ammo", &g_Options.Misc.Exploits.Weapon.infiniteammo);
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("Fly", ImVec2(460, 380));
						{
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Noclip Options");
							ImGui::Checkbox("Enable Noclip", &g_Options.Misc.Exploits.LocalPlayer.Noclip);
							ImGui::Combo("Noclip Keybind", &g_Options.Misc.Exploits.LocalPlayer.NoclipKey, KeyNames, 166);
							ImGui::SliderFloat("Noclip Speed", &g_Options.Misc.Exploits.LocalPlayer.NoClipSpeed, 0.f, 100.f, "%.1f");

							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "FreeCam Options");
							ImGui::Checkbox("Enable Freecamera", &g_Options.Misc.Exploits.LocalPlayer.Freecam);
							ImGui::SliderFloat("Freecamera Speed", &g_Options.Misc.Exploits.LocalPlayer.FreeCamSpeed, 0.f, 100.f, "%.1f");

							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "World Options");
							static bool fixvehpresse2 = false;

							if (ImGui::Button("Teleport to Waypoint", ImVec2(ImGui::GetContentRegionMax().x - 10, 25)))
							{
								Cheat::Exploits::TeleportToWaypoint();
							}

 
							if (ImGui::Button("Teleport to Random Location", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
 
								Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;

 
								float randomX = static_cast<float>(rand() % 10000 - 5000);
								float randomY = static_cast<float>(rand() % 10000 - 5000);
								float randomZ = static_cast<float>(rand() % 10 + 10);
								Vector3D randomCoords = { randomX, randomY, randomZ };

 
								MarkerList.push_back({ randomCoords, XorStr("Random Location") });

 
								Cheat::g_Fivem.TeleportToObject(
									(uint64_t)LocalPlayer,
									LocalPlayer->GetNavigation(),
									LocalPlayer->GetModelInfo(),
									randomCoords,
									randomCoords,
									true
								);
							}

							if (ImGui::Button("Customs teleports", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {

								tpmenu = true;
								aftermenu = false;
								tabtpls1 = true;
								tabtpls2 = false;
								g_Options.General.backgroundblack = true;
							}
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("Vehicle")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Vehicle Miscellaneous");

						ImGui::BeginChild("Vehicle List", ImVec2(300, 380));
						{
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Vehicle Spawn List");

						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(323, 65));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Vehicle Configuration");
						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("Vehicle Settings", ImVec2(460, 190));
						{
							ImGui::Checkbox("Modify Speed Traction", &g_Options.Misc.Exploits.Vehicle.ModifyMinTraction);
							{
								ImGui::SliderFloat("Change Speed", &g_Options.Misc.Exploits.Vehicle.MinTractionValue, 0.0f, 100.0f, "%.1f");
							}

							ImGui::Checkbox("Modify Speed Traction", &g_Options.Misc.Exploits.Vehicle.acelerator);
							{
								ImGui::SliderFloat(("Acceleration"), &g_Options.Misc.Exploits.Vehicle.accelerationvalue, 0.f, 100.f, "%.1f");
								ImGui::SliderFloat(("Traction"), &g_Options.Misc.Exploits.Vehicle.tractionvalue, 0.f, 100.f, "%.1f");
							}

							ImGui::Checkbox(("Godmode"), &g_Options.Misc.Exploits.Vehicle.godmode);
							ImGui::Checkbox(("Rocket Boost"), &g_Options.Misc.Exploits.Vehicle.rocketboost);
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(315, 284));
						ImGui::BeginChild("Vehicle World", ImVec2(460, 190));
						{
							ImGui::SetCursorPos(ImVec2(195, 80));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "In Progres..");
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("Vehicle List")) {

						ImGui::Separator();

						static Cheat::VehicleInfo SelectedVehicle = Cheat::VehicleInfo();

						ImGui::SetCursorPos(ImVec2(10, 70));
						ImGui::BeginChild("List", ImVec2(200, 380));
						{
							ImGui::SetCursorPos(ImVec2(70, 5));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Vehicle List");

							std::vector<Cheat::VehicleInfo> VehicleList = Cheat::g_Fivem.GetVehicleList();

							if (VehicleList.empty()) {

								SelectedVehicle = Cheat::VehicleInfo();
								SelectedVehicle.iIndex = -1;

								const char* noVehiclesMessage = "There are no vehicles nearby!";
								ImVec2 textSize = ImGui::CalcTextSize(noVehiclesMessage);
								float centerX = (ImGui::GetWindowWidth() - textSize.x) * 0.5f;
								float centerY = (ImGui::GetWindowHeight() - textSize.y) * 0.5f;
								ImGui::SetCursorPos(ImVec2(centerX, centerY));
								ImGui::TextColored(ImVec4(1.f, 0.f, 0.f, 1.f), noVehiclesMessage);
							}
							else {
								if (Cheat::g_Fivem.GetLocalPlayerInfo().Ped) {
									for (Cheat::VehicleInfo Current : VehicleList) {
										ImGui::PushID(Current.iIndex);
										{
											std::string Text = Current.Name + " (" +
												std::to_string((int)(Current.Vehicle->GetCoordinate().DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) +
												"m)";

											bool Selected = (Current.Vehicle == SelectedVehicle.Vehicle);

											if (ImGui::Selectable(Text.c_str(), Selected)) {
												SelectedVehicle = Current;
											}

											if (Selected)
												ImGui::SetItemDefaultFocus();
										}
										ImGui::PopID();
									}
								}
							}
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(230, 50));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "");
						ImGui::SetCursorPos(ImVec2(220, 70));
						ImGui::BeginChild("Information", ImVec2(540, 150));
						{
							ImGui::SetCursorPos(ImVec2(6, 2));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Vehicle Information");

							if (SelectedVehicle.iIndex != -1)
							{
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Name: ");
								ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), SelectedVehicle.Name.c_str());

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Status: ");
								ImGui::SameLine();
								bool isUnlocked = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_UNLOCKED;
								bool isLocked = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED;
								bool isLocked1 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKOUT_PLAYER_ONLY;
								bool isLocked2 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_NONE;
								bool isLocked3 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_PLAYER_INSIDE;
								bool isLocked4 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_INITIALLY;
								bool isLocked5 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_FORCE_SHUT_DOORS;
								bool isDamaged = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED;
								bool isLocked6 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_BUT_BOOT_UNLOCKED;
								bool isLocked7 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_NO_PASSENGERS;
								bool isLocked8 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_CANNOT_ENTER;
								bool isLocked9 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_PARTIALLY;
								bool isLocked10 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_NUM_STATES;
								bool isLocked11 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM1;
								bool isLocked12 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM2;
								bool isLocked13 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM3;
								bool isLocked14 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM4;
								bool isLocked15 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM5;
								bool isLocked16 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM6;
								bool isLocked17 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM7;
								bool isLocked18 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM8;
								

								std::string DoorStatus;

								if (isUnlocked)
									DoorStatus = "Unlocked";
								else if (isLocked)
									DoorStatus = "Locked";
								else if (isDamaged)
									DoorStatus = "Locked But Possibly Damaged";

								else if (isLocked1)
									DoorStatus = "Lockout Player Only";
								else if (isLocked2)
									DoorStatus = "Unlocked";
								else if (isLocked3)
									DoorStatus = "Player Inside";
								else if (isLocked4)
									DoorStatus = "Locked";
								else if (isLocked5)
									DoorStatus = "Locked";
								else if (isLocked6)
									DoorStatus = "Unknown";
								else if (isLocked7)
									DoorStatus = "Player Inside - No Passengers";
								else if (isLocked8)
									DoorStatus = "Locked";
								else if (isLocked9)
									DoorStatus = "Locked Partially";
								else if (isLocked10)
									DoorStatus = "Locked";
								else if (isLocked11)
									DoorStatus = "Locked";
								else if (isLocked12)
									DoorStatus = "Locked";
								else if (isLocked13)
									DoorStatus = "Locked";
								else if (isLocked14)
									DoorStatus = "Locked";
								else if (isLocked15)
									DoorStatus = "Locked";
								else if (isLocked16)
									DoorStatus = "Locked";
								else if (isLocked17)
									DoorStatus = "Locked";
								else if (isLocked18)
									DoorStatus = "Locked";
								else {
									DoorStatus = "Locked";
								}

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), (SelectedVehicle.Status + DoorStatus).c_str());

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Index: ");
								ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), std::to_string(SelectedVehicle.iIndex).c_str());

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Distance: ");
								ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f),
									(std::to_string((int)(SelectedVehicle.Vehicle->GetCoordinate().DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) +
										"m").c_str());

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Driver: ");
								std::string DriverName;

 
								uint64_t Driver = SelectedVehicle.Vehicle->GetDriver();

 
								DriverName = (Driver == 0) ? "None" : Cheat::g_Fivem.GetPlayerName(Driver);

								ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), DriverName.c_str());
							}
							else
							{
								ImGui::Text("Select a vehicle first!");
							}
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(228, 222));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Vehicle Options");
						ImGui::SetCursorPos(ImVec2(220, 240));
						ImGui::BeginChild("Options", ImVec2(540, 220));
						{
							if (SelectedVehicle.iIndex != -1)
							{
								static bool fixvehpressed = false;


								ImGui::Columns(2, "VehicleOptionsColumns", false);
								ImGui::SetColumnWidth(0, 200);

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Friendly Options");

 
									ImGui::Checkbox("God Mode", &g_Options.Misc.Exploits.Vehicle.godmode);
								{
									SelectedVehicle.Vehicle->SetInvencible(8);
								}

								if (ImGui::Button(XorStr("Teleport to Vehicle"), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
								{
									fixvehpressed = !fixvehpressed;
									Cheat::g_Fivem.TeleportToObject(
										(uintptr_t)Cheat::g_Fivem.GetLocalPlayerInfo().Ped,
										Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetNavigation(),
										Cheat::g_Fivem.GetLocalPlayerInfo().Ped->GetModelInfo(),
										SelectedVehicle.Vehicle->GetCoordinate(),
										SelectedVehicle.Vehicle->GetCoordinate(),
										true
									);
								}

								bool isUnlocked = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_UNLOCKED;
								bool isLocked = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED;
								bool isLocked1 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKOUT_PLAYER_ONLY;
								bool isLocked2 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_NONE;
								bool isLocked3 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_PLAYER_INSIDE;
								bool isLocked4 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_INITIALLY;
								bool isLocked5 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_FORCE_SHUT_DOORS;
								bool isDamaged = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_BUT_CAN_BE_DAMAGED;
								bool isLocked6 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_BUT_BOOT_UNLOCKED;
								bool isLocked7 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_NO_PASSENGERS;
								bool isLocked8 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_CANNOT_ENTER;
								bool isLocked9 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_PARTIALLY;
								bool isLocked10 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_NUM_STATES;
								bool isLocked11 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM1;
								bool isLocked12 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM2;
								bool isLocked13 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM3;
								bool isLocked14 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM4;
								bool isLocked15 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM5;
								bool isLocked16 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM6;
								bool isLocked17 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM7;
								bool isLocked18 = SelectedVehicle.Vehicle->GetLockState() == CARLOCK_LOCKED_EXCEPT_TEAM8;
								bool PlayerInside = SelectedVehicle.Vehicle->GetDriver();

 
								if (isUnlocked || isDamaged || isLocked2)
								{
 
									if (ImGui::Button(XorStr("Lock door"), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
									{
										SelectedVehicle.Vehicle->SetLockState(CARLOCK_LOCKED);
									}
								}
								else if (isLocked || isLocked1 || isLocked3 || isLocked4 || isLocked5 || isLocked6 || isLocked7 || isLocked8 || isLocked9 || isLocked10 || isLocked11 || isLocked12 || isLocked13 || isLocked14 || isLocked15 || isLocked16 || isLocked17 || isLocked18)
								{
 
									if (ImGui::Button(XorStr("Unlock door"), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
									{
										SelectedVehicle.Vehicle->SetLockState(CARLOCK_UNLOCKED);
									}
								}

								if (ImGui::Button("Unlock prohibited Vehicle"))
								{
									Cheat::Exploits::UnlockClosestVehicle();
								}

								if (ImGui::Button("Repair Vehicle", ImVec2(ImGui::GetContentRegionAvail().x, 25)))
								{
									SelectedVehicle.Vehicle->FixVehicle();
								}

								ImGui::NextColumn();

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Troll Options");

								if (ImGui::Button("Teleport to me", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
									if (LocalPlayer && SelectedVehicle.Vehicle) {
 
										Vector3D LocalPlayerCoords = LocalPlayer->GetCoordinate();

 
										Cheat::g_Fivem.TeleportToObject(
											(uint64_t)SelectedVehicle.Vehicle,
											SelectedVehicle.Vehicle->GetNavigation(),
											SelectedVehicle.Vehicle->GetModelInfo(),
											LocalPlayerCoords,
											LocalPlayerCoords,
											true
										);
									}
								}

								if (ImGui::Button("Freeze Driver", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									if (SelectedVehicle.Vehicle) {
										auto driver = SelectedVehicle.Vehicle->GetDriver();

										if (driver) {
											SelectedVehicle.Vehicle->SetDriver(0);
										}
									}
								}

								if (ImGui::Button(XorStr("Explode car"), ImVec2(ImGui::GetContentRegionAvail().x, 25)))
								{
									(uint64_t)SelectedVehicle.Vehicle,
									SelectedVehicle.Vehicle->GetNavigation(),
									SelectedVehicle.Vehicle->GetModelInfo(),
									SelectedVehicle.Vehicle->ExplodeCar(g_Options.Misc.Exploits.Vehicle.ExplodeCar);
								}

								ImGui::Columns(1);
							}
							else
							{
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Select a vehicle first!");
							}
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

 
					if (ImGui::BeginTabItem("Players list")) {

						ImGui::Separator();
						static Cheat::Entity SelectedEntity = Cheat::Entity();

 
						ImGui::SetCursorPos(ImVec2(10, 70));
						ImGui::BeginChild("Players", ImVec2(200, 380));
						{
							ImGui::SetCursorPos(ImVec2(70, 5));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Player List");

							std::vector<Cheat::Entity> PlayerList;

 
							for (Cheat::Entity Current : Cheat::g_Fivem.GetEntitiyList()) {
								if (!Current.StaticInfo.bIsNPC && Current.StaticInfo.Ped && !Current.StaticInfo.bIsLocalPlayer) {
									PlayerList.push_back(Current);
								}
							}

							if (PlayerList.empty()) {

								SelectedEntity = Cheat::Entity();
								SelectedEntity.StaticInfo.iIndex = -1;

								const char* noPlayersMessage = "There are no players nearby!";
								ImVec2 textSize = ImGui::CalcTextSize(noPlayersMessage);
								float centerX = (ImGui::GetWindowWidth() - textSize.x) * 0.5f;
								float centerY = (ImGui::GetWindowHeight() - textSize.y) * 0.5f;
								ImGui::SetCursorPos(ImVec2(centerX, centerY));
								ImGui::TextColored(ImVec4(1.f, 0.f, 0.f, 1.f), noPlayersMessage);
							}
							else {
								if (Cheat::g_Fivem.GetLocalPlayerInfo().Ped) {
									for (Cheat::Entity Current : PlayerList) {
										ImGui::PushID(Current.StaticInfo.iIndex);
										{
											std::string Text = Current.StaticInfo.Name + XorStr(" (") +
												std::to_string((int)(Current.Cordinates.DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) + XorStr("m)");

											if (Current.StaticInfo.bIsFriend)
												Text += XorStr(" (friend)");

											bool Selected = (Current.StaticInfo.Ped == SelectedEntity.StaticInfo.Ped);

											if (ImGui::Selectable(Text.c_str(), Selected)) {
												SelectedEntity = Current;
											}

											if (Selected)
												ImGui::SetItemDefaultFocus();
										}
										ImGui::PopID();
									}
								}
							}
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(230, 50));
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "");
						ImGui::SetCursorPos(ImVec2(220, 70));
						ImGui::BeginChild("Information", ImVec2(540, 150));
						{
							ImGui::SetCursorPos(ImVec2(6, 2));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Player Information");

							if (SelectedEntity.StaticInfo.iIndex != -1) {
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Name: "); ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), SelectedEntity.StaticInfo.Name.c_str());
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Index: "); ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), std::to_string(SelectedEntity.StaticInfo.iIndex).c_str());
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "ID: "); ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), std::to_string(SelectedEntity.StaticInfo.NetId).c_str());
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Distance: "); ImGui::SameLine();
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), (std::to_string((int)(SelectedEntity.Cordinates.DistTo(Cheat::g_Fivem.GetLocalPlayerInfo().WorldPos))) + "m").c_str());

								Cheat::CWeaponManager* WeaponManager = SelectedEntity.StaticInfo.Ped->GetWeaponManager();
								if (WeaponManager) {
									Cheat::CWeaponInfo* WeaponInfo = WeaponManager->GetWeaponInfo();
									if (WeaponInfo) {
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Weapon: "); ImGui::SameLine();
										ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), WeaponInfo->GetWeaponName().c_str());
									}
								}
							}
							else {
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Select a player first!");
							}
						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(220, 240));
						ImGui::BeginChild("Options", ImVec2(540, 220));
						{
							if (SelectedEntity.StaticInfo.iIndex != -1) {

								static bool manageFriend = false;

								ImGui::Columns(2, "PlayerOptionsColumns", false);
								ImGui::SetColumnWidth(0, 200);

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Friendly Options");
								if (ImGui::Checkbox("Friend", &manageFriend)) {
									if (!SelectedEntity.StaticInfo.bIsFriend) {
										Cheat::g_Fivem.FriendList[SelectedEntity.StaticInfo.Ped] = SelectedEntity.StaticInfo;
										SelectedEntity.StaticInfo.bIsFriend = true;
									}
									else {
										Cheat::g_Fivem.FriendList.erase(SelectedEntity.StaticInfo.Ped);
										SelectedEntity.StaticInfo.bIsFriend = false;
									}
								}

								if (ImGui::Checkbox("Spectate Player", &g_Options.Misc.Exploits.LocalPlayer.bIsSpectatingEntity))
								{
									if (g_Options.Misc.Exploits.LocalPlayer.bIsSpectatingEntity)
									{
										if (SelectedEntity.StaticInfo.Ped)
										{
											Cheat::g_Fivem.SpectatePedFix((uint64_t)SelectedEntity.StaticInfo.Ped, true);
											g_Options.Misc.Exploits.LocalPlayer.SpectatingEntity = (uint64_t)SelectedEntity.StaticInfo.Ped;
										}
										else
										{
											g_Options.Misc.Exploits.LocalPlayer.bIsSpectatingEntity = false;
										}
									}
									else
									{
										Cheat::g_Fivem.SpectatePedFix(0, false);
										g_Options.Misc.Exploits.LocalPlayer.SpectatingEntity = 0;
									}
								}

								if (ImGui::Button("Steal Outfit"))
								{
									Cheat::CPed* ped = SelectedEntity.StaticInfo.Ped;

									if (ped)
									{
										uintptr_t drawhandler = FrameWork::Memory::ReadMemory<uintptr_t>(reinterpret_cast<uintptr_t>(ped) + 0x48);

										BYTE shoes = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0x100);
										BYTE leg = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0xF8);
										BYTE body = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0x114);
										BYTE tshirt = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0x108);
										BYTE mask = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0xEC);
										BYTE hand = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0xF4);
										BYTE bag = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0xFC);
										BYTE armor = FrameWork::Memory::ReadMemory<BYTE>(drawhandler + 0x10C);

										uintptr_t local_drawhandler = FrameWork::Memory::ReadMemory<uintptr_t>(reinterpret_cast<uintptr_t>(Cheat::g_Fivem.GetLocalPlayerInfo().Ped) + 0x48);

										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0x100, shoes);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0xF8, leg);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0x114, body);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0x108, tshirt);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0xEC, mask);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0xF4, hand);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0xFC, bag);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0x10C, armor);
										FrameWork::Memory::WriteMemory<BYTE>(local_drawhandler + 0xAC, 0.f);
									}
								}

								ImGui::NextColumn();

								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Troll Options");

								if (ImGui::Button("Teleport to player", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
									Cheat::g_Fivem.TeleportToObject(
										(uint64_t)LocalPlayer,
										LocalPlayer->GetNavigation(),
										LocalPlayer->GetModelInfo(),
										SelectedEntity.StaticInfo.Ped->GetCoordinate(),
										SelectedEntity.StaticInfo.Ped->GetCoordinate(),
										true);
								}

								if (ImGui::Button("Teleport Nearby Vehicles to Selected Player", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									Cheat::CPed* SelectedPlayer = SelectedEntity.StaticInfo.Ped;

									if (SelectedPlayer) {
										Vector3D SelectedPlayerCoords = SelectedPlayer->GetCoordinate();

										std::vector<Cheat::VehicleInfo> VehicleList = Cheat::g_Fivem.GetVehicleList();

										if (!VehicleList.empty()) {
											for (Cheat::VehicleInfo CurrentVehicle : VehicleList) {
												if (CurrentVehicle.Vehicle) {
													float Distance = CurrentVehicle.Vehicle->GetCoordinate().DistTo(SelectedPlayerCoords);

													if (Distance <= 3500.0f) {
														Cheat::g_Fivem.TeleportToObject(
															(uint64_t)CurrentVehicle.Vehicle,
															CurrentVehicle.Vehicle->GetNavigation(),
															CurrentVehicle.Vehicle->GetModelInfo(),
															SelectedPlayerCoords,
															SelectedPlayerCoords,
															true
														);
													}
												}
											}
										}
									}
								}

								if (ImGui::Button("Teleport to in Vehicle", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									Cheat::CPed* SelectedPlayer = SelectedEntity.StaticInfo.Ped;
									if (SelectedPlayer) {
										Vector3D SelectedPlayerCoords = SelectedPlayer->GetCoordinate();

										std::vector<Cheat::VehicleInfo> VehicleList = Cheat::g_Fivem.GetVehicleList();

										if (!VehicleList.empty()) {
											for (Cheat::VehicleInfo CurrentVehicle : VehicleList) {
												if (CurrentVehicle.Vehicle) {
													float Distance = CurrentVehicle.Vehicle->GetCoordinate().DistTo(SelectedPlayerCoords);

													if (Distance <= 100.0f) {
														Cheat::g_Fivem.TeleportToObject(
															(uint64_t)CurrentVehicle.Vehicle,
															CurrentVehicle.Vehicle->GetNavigation(),
															CurrentVehicle.Vehicle->GetModelInfo(),
															SelectedPlayerCoords,
															SelectedPlayerCoords,
															true
														);
													}
												}
											}
										}
									}
								}

								if (ImGui::Button("Teleport to me", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									Cheat::CPed* LocalPlayer = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
									Vector3D LocalPlayerCoords = LocalPlayer->GetCoordinate();
									Cheat::g_Fivem.TeleportToObject(
										(uint64_t)SelectedEntity.StaticInfo.Ped,
										LocalPlayer->GetNavigation(),
										LocalPlayer->GetModelInfo(),
										LocalPlayerCoords,
										LocalPlayerCoords,
										true);
								}

								if (ImGui::Button("Kick Vehicles to Player", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									if (SelectedEntity.StaticInfo.Ped) {
										Cheat::CPed* SelectedPlayer = SelectedEntity.StaticInfo.Ped;
										Vector3D SelectedPlayerCoords = SelectedPlayer->GetCoordinate();

										std::vector<Cheat::VehicleInfo> VehicleList = Cheat::g_Fivem.GetVehicleList();

										if (!VehicleList.empty()) {
											for (const Cheat::VehicleInfo& Current : VehicleList) {
												if (Current.Vehicle) {
													float distance = Current.Vehicle->GetCoordinate().DistTo(SelectedPlayerCoords);
													if (distance < 600.0f) {
														Cheat::g_Fivem.TeleportToObject(
															(uint64_t)Current.Vehicle,
															SelectedPlayer->GetNavigation(),
															SelectedPlayer->GetModelInfo(),
															SelectedPlayerCoords,
															SelectedPlayerCoords,
															true
														);
													}
												}
											}
										}
									}
								}


								if (ImGui::Button("Explode Player", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									if (SelectedEntity.StaticInfo.Ped) {
										uint64_t SelectedPedHandle = (uint64_t)SelectedEntity.StaticInfo.Ped;
										SelectedEntity.StaticInfo.Ped->explomeele(g_Options.Misc.Exploits.LocalPlayer.explodeplayer);
									}
								}

								if (ImGui::Button("Crash", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									Cheat::CPed* TargetPlayer = SelectedEntity.StaticInfo.Ped;
									SelectedEntity.StaticInfo.Ped = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
									SelectedEntity.StaticInfo.Ped->ExplodePlayers(GRENADE);
								}

								if (ImGui::Button("Taze Player", ImVec2(ImGui::GetContentRegionAvail().x, 25))) {
									Cheat::CPed* TargetPlayer = SelectedEntity.StaticInfo.Ped;
									SelectedEntity.StaticInfo.Ped = Cheat::g_Fivem.GetLocalPlayerInfo().Ped;
									SelectedEntity.StaticInfo.Ped->TazePlayer();
								}

								ImGui::Columns(1);

							}
							else {
								ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Select a player first!");
							}
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("Executor")) {
						ImGui::Separator();
						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Lua Executor");

						static char lua_code[1024 * 16] = "";
						static char lua_output[1024 * 16] = "";

						ImGui::InputTextMultiline("##LuaEditor", lua_code, IM_ARRAYSIZE(lua_code), ImVec2(-10, 350), ImGuiInputTextFlags_AllowTabInput);

						ImGui::PopStyleColor(3);

ImGuiIO& io = ImGui::GetIO();
if (ImGui::GetActiveID() != 0 && (io.WantTextInput || ImGui::IsAnyItemActive())) {
	GlobalKeyboardInput::enabled = true;

	UINT msg; WPARAM wParam; LPARAM lParam;
	BYTE keyboardState[256] = {0};
	GetKeyboardState(keyboardState);
	bool ctrlDown = (keyboardState[VK_CONTROL] & 0x80) != 0;
	bool shiftDown = (keyboardState[VK_SHIFT] & 0x80) != 0;

	while (GlobalKeyboardInput::GetKeyEvent(msg, wParam, lParam)) {
		if (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN) {
			if (ctrlDown && wParam == 'C') {
				io.AddKeyEvent(ImGuiKey_LeftCtrl, true);
				io.AddKeyEvent(ImGuiKey_C, true);
				io.AddKeyEvent(ImGuiKey_C, false);
				io.AddKeyEvent(ImGuiKey_LeftCtrl, false);
				continue;
			}
			if (ctrlDown && wParam == 'V') {
				io.AddKeyEvent(ImGuiKey_LeftCtrl, true);
				io.AddKeyEvent(ImGuiKey_V, true);
				io.AddKeyEvent(ImGuiKey_V, false);
				io.AddKeyEvent(ImGuiKey_LeftCtrl, false);
				continue;
			}
			if (ctrlDown && wParam == 'A') {
				io.AddKeyEvent(ImGuiKey_LeftCtrl, true);
				io.AddKeyEvent(ImGuiKey_A, true);
				io.AddKeyEvent(ImGuiKey_A, false);
				io.AddKeyEvent(ImGuiKey_LeftCtrl, false);
				continue;
			}
		}
	}

	wchar_t ch;
	while (GlobalKeyboardInput::GetChar(ch)) {
		if (ch == 8) {
			io.AddKeyEvent(ImGuiKey_Backspace, true);
			io.AddKeyEvent(ImGuiKey_Backspace, false);
			continue;
		}
		if (ch == 13 || ch == 10) {
			io.AddInputCharacter('\n');
			continue;
		}
		if (ch == 37) {
			io.AddKeyEvent(ImGuiKey_LeftArrow, true);
			io.AddKeyEvent(ImGuiKey_LeftArrow, false);
			continue;
		}
		if (ch == 38) {
			io.AddKeyEvent(ImGuiKey_UpArrow, true);
			io.AddKeyEvent(ImGuiKey_UpArrow, false);
			continue;
		}
		if (ch == 39) {
			io.AddKeyEvent(ImGuiKey_RightArrow, true);
			io.AddKeyEvent(ImGuiKey_RightArrow, false);
			continue;
		}
		if (ch == 40) {
			io.AddKeyEvent(ImGuiKey_DownArrow, true);
			io.AddKeyEvent(ImGuiKey_DownArrow, false);
			continue;
		}
		io.AddInputCharacter((unsigned int)ch);
	}
} else {
	GlobalKeyboardInput::enabled = false;
	GlobalKeyboardInput::Clear();
}

						if (ImGui::Button("Execute")) {

						}

						ImGui::SameLine();

static ImGui::FileBrowser fileDialog(ImGuiFileBrowserFlags_CloseOnEsc | ImGuiFileBrowserFlags_EnterNewFilename);
fileDialog.SetTitle("📁 Import File");
static std::vector<std::string> typeFilters = { ".lua", ".txt" };
static int currentTypeFilter = 0;
fileDialog.SetTypeFilters(typeFilters);
fileDialog.SetCurrentTypeFilterIndex(currentTypeFilter);


if (ImGui::Button("Import")) {
	fileDialog.Open();
}

fileDialog.Display();

if (fileDialog.HasSelected()) {
	std::string selectedFile = fileDialog.GetSelected().string();
	std::ifstream in(selectedFile);
	if (in) {
		std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
		strncpy(lua_code, content.c_str(), sizeof(lua_code) - 1);
		lua_code[sizeof(lua_code) - 1] = '\0';
	}
	fileDialog.ClearSelected();
}

						ImGui::SameLine();

						const char* resources_list[] = {
							"_cfx_internal", "fivem", "hardcap", "anti-cheat", "esx_mafia", "esx_gopostal",
							"esx_jail", "mysql-async", "es_admin2", "async", "es_extended", "esx_barbershop",
							"esx_clotheshop", "esx_datastore", "esx_garage", "esx_identity", "esx_lscustom",
							"esx_menu_default", "esx_menu_dialog", "esx_menu_list", "esx_property", "esx_shops",
							"esx_sit", "esx_vehicleshop", "esx_weashops", "es_camera", "instance", "skinchanger",
							"mellotrainer", "bob74_ipl", "coordsaver", "loadingscreen"
						};

						static int selected_resource = 0;

						if (ImGui::Combo("Select Resource", &selected_resource, resources_list, IM_ARRAYSIZE(resources_list))) {
							const char* selected_resource_name = resources_list[selected_resource];

							std::cout << "Resource Selected: " << selected_resource_name << std::endl;
						}


						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("Triggers")) {
						ImGui::Separator();

						ImGui::SetCursorPos(ImVec2(10, 70));
						ImGui::BeginChild("servertriggers", ImVec2(200, 380));
						{
							ImGui::SetCursorPos(ImVec2(60, 180));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "In progress..");;

						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("Resources")) {
						ImGui::Separator();
						Cheat::ResourceInfo SelectedResource;

						ImGui::SetCursorPos(ImVec2(10, 70));
						ImGui::BeginChild("Resources", ImVec2(200, 380));
						{
							ImGui::SetCursorPos(ImVec2(70, 5));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Resource List");

							std::vector<Cheat::ResourceInfo> ResourceList;
							for (Cheat::ResourceInfo Current : Cheat::g_Fivem.GetResources()) {
								if (Current.Resource && !Current.bIsLocalResource) {
									ResourceList.push_back(Current);
								}
							}


							if (ResourceList.empty()) {
								SelectedResource = Cheat::ResourceInfo();

								const char* noResourcesMessage = "No resources available!";
								ImVec2 textSize = ImGui::CalcTextSize(noResourcesMessage);
								float centerX = (ImGui::GetWindowWidth() - textSize.x) * 0.5f;
								float centerY = (ImGui::GetWindowHeight() - textSize.y) * 0.5f;
								ImGui::SetCursorPos(ImVec2(centerX, centerY));
								ImGui::TextColored(ImVec4(1.f, 0.f, 0.f, 1.f), noResourcesMessage);
							}
							else {
								for (const Cheat::ResourceInfo& Current : ResourceList) {
									ImGui::PushID(Current.iIndex);
									{
										std::string Text = Current.Name;
										if (Current.bIsRunning)
											Text += " (Running)";
										else
											Text += " (Stopped)";

										bool Selected = (Current.Resource == SelectedResource.Resource);
										if (ImGui::Selectable(Text.c_str(), Selected)) {
											SelectedResource = Current;
										}

										if (Selected)
											ImGui::SetItemDefaultFocus();
									}
									ImGui::PopID();
								}
							}
						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

					if (ImGui::BeginTabItem("Settings")) {
						ImGui::Separator();;

						ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Configuration");


						ImGui::BeginChild("oxbexternal", ImVec2(300, 380));
						{
							ImGui::SetCursorPos(ImVec2(10, 4));
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "KeyBinds Configuration");

							ImGui::Combo("Health Key", &g_Options.General.HealthKey, KeyNames, 166);
							ImGui::Combo("Armor Key", &g_Options.General.ArmorKey, KeyNames, 166);
							ImGui::Combo("Kill Key", &g_Options.General.KillKey, KeyNames, 166);

							ImGui::Spacing();
							ImGui::Separator();

							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "OxB | PvP Menu");
							if (ImGui::Button("Change Menu", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
								pvpmenu = true;
								trollmenu = false;
							}

							ImGui::Spacing();
							ImGui::Separator();

							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Configuration by Clipboard");

							if (ImGui::Button("Import by Clipboard", ImVec2(ImGui::GetContentRegionAvail().x - 10, 25))) {
								ConfigManager.ImportFromClipboard();
							}
							if (ImGui::Button("Export To Clipboard", ImVec2(ImGui::GetContentRegionAvail().x - 10, 25))) {
								ConfigManager.ExportToClipboard();
							}

						}
						ImGui::EndChild();

						ImGui::SetCursorPos(ImVec2(315, 88));
						ImGui::BeginChild("menusettings", ImVec2(460, 380));
						{
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "More options");

							ImGui::Combo("Menu Key", &g_Options.General.MenuKey, KeyNames, 166);
							ImGui::Combo("PanicKey", &g_Options.General.PanicKey, KeyNames, 166);

							ImGui::Checkbox("Capture Bypass", &g_Options.General.CaptureBypass);
							ImGui::SameLine();
							ImGui::Checkbox("Streamproof", &g_Options.General.streamode);
							ImGui::Spacing();
							ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.6f), "Customization");
							ImGui::Checkbox("Menu shadow", &g_Options.General.menushade);
							ImGui::SameLine();
							ImGui::Checkbox("Particles", &g_Options.General.dotsenabled);
							ImGui::SameLine();
							ImGui::Checkbox("Background", &g_Options.General.backgroundblack);
							ImGui::Checkbox("FPS", &g_Options.General.menufpsenabled);
							ImGui::SameLine();
							ImGui::Checkbox("Disable Move", &g_Options.General.nomove);

							if (GetAsyncKeyState(g_Options.General.PanicKey) & 0x8000) {
								g_Options.General.ShutDown = true;
								ExitProcess(0);
							}

							if (ImGui::Button("Unload", ImVec2(ImGui::GetContentRegionMax().x - 10, 25))) {
								g_Options.General.ShutDown = true;
								ExitProcess(0);
							}

						}
						ImGui::EndChild();

						ImGui::EndTabItem();
					}

				}
				ImGui::EndTabBar();
				ImGui::End();
			}
		}
	}

	void Interface::WindowProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
	{
		switch (uMsg)
		{
		case WM_SIZE:
			if (wParam != SIZE_MINIMIZED)
			{
				ResizeWidht = (UINT)LOWORD(lParam);
				ResizeHeight = (UINT)HIWORD(lParam);
			}
			break;
		}

		if (bIsMenuOpen)
		{
			ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam);
		}
	}

	void Interface::HandleMenuKey()
	{
		static bool MenuKeyDown = false;
		if (GetAsyncKeyState(g_Options.General.MenuKey) & 0x8000)
		{
			if (!MenuKeyDown)
			{
				MenuKeyDown = true;
				bIsMenuOpen = !bIsMenuOpen;

			   if (bIsMenuOpen)
			   {
				   SetWindowLongPtr(hWindow, GWL_EXSTYLE, WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE);
				   SetForegroundWindow(hWindow);
			   }
			   else
			   {
				   SetWindowLongPtr(hWindow, GWL_EXSTYLE, WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE);
			   }
			}
		}
		else
		{
			MenuKeyDown = false;
		}
	}

	void Interface::ShutDown()
	{
		ImGui_ImplDX11_Shutdown();
		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}

}