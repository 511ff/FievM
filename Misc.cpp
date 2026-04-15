#include "Misc.hpp"

#include <algorithm>
#include <winhttp.h>
#include <sstream>
#include <tchar.h>

static DWORD DuplicateWinloginToken(DWORD dwSessionId, DWORD dwDesiredAccess, PHANDLE phToken)
{
	DWORD dwErr;
	PRIVILEGE_SET ps;

	ps.PrivilegeCount = 1;
	ps.Control = PRIVILEGE_SET_ALL_NECESSARY;

	if (LookupPrivilegeValue(NULL, SE_TCB_NAME, &ps.Privilege[0].Luid)) {
		HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
		if (INVALID_HANDLE_VALUE != hSnapshot) {
			BOOL bCont, bFound = FALSE;
			PROCESSENTRY32 pe;

			pe.dwSize = sizeof(pe);
			dwErr = ERROR_NOT_FOUND;

			for (bCont = Process32First(hSnapshot, &pe); bCont; bCont = Process32Next(hSnapshot, &pe)) {
				HANDLE hProcess;

				if (0 != _tcsicmp(pe.szExeFile, XorStr(L"winlogon.exe")))
				{
					continue;
				}

				hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
				if (hProcess) {
					HANDLE hToken;
					DWORD dwRetLen, sid;

					if (OpenProcessToken(hProcess, TOKEN_QUERY | TOKEN_DUPLICATE, &hToken)) {
						BOOL fTcb;

						if (PrivilegeCheck(hToken, &ps, &fTcb) && fTcb) {
							if (GetTokenInformation(hToken, TokenSessionId, &sid, sizeof(sid), &dwRetLen) && sid == dwSessionId) {
								bFound = TRUE;
								if (DuplicateTokenEx(hToken, dwDesiredAccess, NULL, SecurityImpersonation, TokenImpersonation, phToken)) {
									dwErr = ERROR_SUCCESS;
								}
								else {
									dwErr = GetLastError();
								}
							}
						}
						CloseHandle(hToken);
					}
					CloseHandle(hProcess);
				}

				if (bFound) break;
			}

			CloseHandle(hSnapshot);
		}
		else {
			dwErr = GetLastError();
		}
	}
	else {
		dwErr = GetLastError();
	}


	return dwErr;
}

static DWORD CreateUIAccessToken(PHANDLE phToken)
{
	DWORD dwErr;
	HANDLE hTokenSelf;

	if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY | TOKEN_DUPLICATE, &hTokenSelf))
	{
		DWORD dwSessionId, dwRetLen;

		if (GetTokenInformation(hTokenSelf, TokenSessionId, &dwSessionId, sizeof(dwSessionId), &dwRetLen))
		{
			HANDLE hTokenSystem;

			dwErr = DuplicateWinloginToken(dwSessionId, TOKEN_IMPERSONATE, &hTokenSystem);
			if (ERROR_SUCCESS == dwErr)
			{
				if (SetThreadToken(NULL, hTokenSystem))
				{
					if (DuplicateTokenEx(hTokenSelf, TOKEN_QUERY | TOKEN_DUPLICATE | TOKEN_ASSIGN_PRIMARY | TOKEN_ADJUST_DEFAULT, NULL, SecurityAnonymous, TokenPrimary, phToken))
					{
						BOOL bUIAccess = TRUE;

						if (!SetTokenInformation(*phToken, TokenUIAccess, &bUIAccess, sizeof(bUIAccess)))
						{
							dwErr = GetLastError();
							CloseHandle(*phToken);
						}
					}
					else
					{
						dwErr = GetLastError();
					}
					RevertToSelf();
				}
				else
				{
					dwErr = GetLastError();
				}
				CloseHandle(hTokenSystem);
			}
		}
		else
		{
			dwErr = GetLastError();
		}

		CloseHandle(hTokenSelf);
	}
	else
	{
		dwErr = GetLastError();
	}

	return dwErr;
}

static BOOL CheckForUIAccess(DWORD* pdwErr, BOOL* pfUIAccess)
{
	BOOL result = FALSE;
	HANDLE hToken;

	if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken))
	{
		DWORD dwRetLen;

		if (GetTokenInformation(hToken, TokenUIAccess, pfUIAccess, sizeof(*pfUIAccess), &dwRetLen))
		{
			result = TRUE;
		}
		else
		{
			*pdwErr = GetLastError();
		}
		CloseHandle(hToken);
	}
	else
	{
		*pdwErr = GetLastError();
	}

	return result;
}


namespace FrameWork
{
	int Misc::RandomInt(int Lower, int Max)
	{
		return (rand() % (Max - Lower + 1)) + Lower;
	}

	std::wstring Misc::RandomString(size_t Length)
	{
		auto Randchar = []() -> char
			{
				const char* Charset = XorStr("0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");
				const size_t MaxIndex = (sizeof(Charset) - 1);
				return Charset[rand() % MaxIndex];
			};

		std::wstring Str(Length, 0);
		std::generate_n(Str.begin(), Length, Randchar);
		return Str;
	}

	std::string Misc::Wstring2String(std::wstring Input)
	{
		return std::string(Input.begin(), Input.end());
	}

	std::wstring Misc::String2WString(std::string Input)
	{
		return std::wstring(Input.begin(), Input.end());
	}

	void Misc::ShutDownConsole()
	{
		SafeCall(FreeConsole)();
	}

	std::string Misc::DownloadServerInfo(std::wstring IP, int PORT)
	{
		HINTERNET hSession = WinHttpOpen(XorStr(L"A WinHTTP FiveM Request Program/1.0"), WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);

		if (hSession)
		{
			HINTERNET hConnect = WinHttpConnect(hSession, IP.c_str(), PORT, 0);

			if (hConnect)
			{
				HINTERNET hRequest = WinHttpOpenRequest(hConnect, XorStr(L"GET"), XorStr(L"/players.json"), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, 0);

				if (hRequest)
				{
					if (WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0))
					{
						if (WinHttpReceiveResponse(hRequest, NULL)) 
						{
							DWORD dwSize = 0;
							DWORD dwDownloaded = 0;
							LPSTR pszOutBuffer;
							BOOL  bResults = FALSE;
							std::string Response;

							do 
							{
								dwSize = 0;
								if (WinHttpQueryDataAvailable(hRequest, &dwSize))
								{
									pszOutBuffer = new char[dwSize + 1];
									if (!pszOutBuffer)
									{
										dwSize = 0;
									}
									else
									{
										ZeroMemory(pszOutBuffer, dwSize + 1);

										if (WinHttpReadData(hRequest, (LPVOID)pszOutBuffer, dwSize, &dwDownloaded))
											Response.append(pszOutBuffer, dwDownloaded);
									}

									delete[] pszOutBuffer;
								}

							} while (dwSize > 0);

							return Response;
						}
					}

					WinHttpCloseHandle(hRequest);
				}

				WinHttpCloseHandle(hConnect);
			}

			WinHttpCloseHandle(hSession);
		}

		return NULL;
	}

	RTL_OSVERSIONINFOW Misc::GetRealOSVersion()
	{
		HMODULE hMod = SafeCall(GetModuleHandleW)(XorStr(L"ntdll.dll"));
		if (hMod)
		{
			RtlGetVersionPtr fxPtr = (RtlGetVersionPtr)SafeCall(GetProcAddress)(hMod, XorStr("RtlGetVersion"));
			if (fxPtr != nullptr)
			{
				RTL_OSVERSIONINFOW rovi = { 0 };
				rovi.dwOSVersionInfoSize = sizeof(rovi);
				if (fxPtr(&rovi) == 0x00000000)
				{
					return rovi;
				}
			}
		}
		RTL_OSVERSIONINFOW rovi = { 0 };
		return rovi;
	}

	std::string Misc::GetWindowsFullBuildNumber()
	{
		DWORD Dummy;
		DWORD VersionSize = SafeCall(GetFileVersionInfoSizeA)(XorStr("kernel32.dll"), &Dummy);
		if (VersionSize == 0)
			return NULL;

		std::unique_ptr<BYTE[]> pBuffer(new BYTE[VersionSize]);
		if (!SafeCall(GetFileVersionInfoA)(XorStr("kernel32.dll"), 0, VersionSize, pBuffer.get()))
			return NULL;

		VS_FIXEDFILEINFO* pFileInfo;
		UINT VersionLength;
		if (!SafeCall(VerQueryValueA)(pBuffer.get(), XorStr("\\"), reinterpret_cast<void**>(&pFileInfo), &VersionLength))
			return NULL;

		std::stringstream aa;

		aa << HIWORD(pFileInfo->dwProductVersionMS) << XorStr(".") << LOWORD(pFileInfo->dwProductVersionMS) << XorStr(".") << HIWORD(pFileInfo->dwProductVersionLS) << XorStr(".") << LOWORD(pFileInfo->dwProductVersionLS);

		return aa.str();
	}

	bool Misc::HaveUIAccessPermission()
	{
		DWORD dwErr;
		HANDLE hTokenUIAccess;
		BOOL fUIAccess;
		if (CheckForUIAccess(&dwErr, &fUIAccess))
		{
			if (fUIAccess)
			{
				return true;
			}

			return false;
		}

		return false;
	}

	void Misc::GetUIAccessPermission()
	{
		DWORD dwErr;
		HANDLE hTokenUIAccess;
		BOOL fUIAccess;
		if (CheckForUIAccess(&dwErr, &fUIAccess))
		{
			if (!fUIAccess)
			{
				dwErr = CreateUIAccessToken(&hTokenUIAccess);
				if (ERROR_SUCCESS == dwErr)
				{
					STARTUPINFO si;
					PROCESS_INFORMATION pi;

					GetStartupInfo(&si);
					if (CreateProcessAsUser(hTokenUIAccess, NULL, GetCommandLine(), NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
						CloseHandle(pi.hProcess), CloseHandle(pi.hThread);
						ExitProcess(0);
					}
					else {
						dwErr = GetLastError();
					}

					CloseHandle(hTokenUIAccess);
				}
			}
		}
	}

	ImColor Misc::Float4ToImColor(float* Input)
	{
		return ImColor(Input[0], Input[1], Input[2], Input[3]);
	}
}