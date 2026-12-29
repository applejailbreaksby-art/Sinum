#include "../../framework.h"
#include "CurlHttp.h"

FString FCurlHttpRequest::GetURL()
{
	FString Result;
	return ((FString& (*)(FCurlHttpRequest*, FString&))(*VTable))(this, Result);
}

void FCurlHttpRequest::SetURL(FString URL)
{
	((void (*)(FCurlHttpRequest*, FString&))(VTable[10]))(this, URL);
}

FCurlHttpRequest* FCurlHttpRequest::RedirectRequest()
{
    FString RawURL = this->GetURL();
    if (!RawURL.c_str()) return this;

    std::wstring URL(RawURL.c_str());

    const std::vector<std::wstring> Domains = {
        L"game-social.epicgames.com",
        L"ol.epicgames.com",
        L"ol.epicgames.net",
        L"on.epicgames.com",
        L"ak.epicgames.com",
        L"epicgames.dev",
        L"epicgames.com"
    };

    for (const auto& Domain : Domains)
    {
        size_t PathIndex = URL.find(Domain);
        if (PathIndex != std::wstring::npos)
        {
            size_t PathStart = PathIndex + Domain.length();
            std::wstring Path = URL.substr(PathStart);

            // Если после домена идёт порт (например :443), пропускаем его до первого '/'
            if (!Path.empty() && Path[0] == L':')
            {
                size_t SlashPos = Path.find(L'/');
                if (SlashPos != std::wstring::npos)
                    Path = Path.substr(SlashPos);
                else
                    Path = L"";
            }

            std::wstring NewURL = std::wstring(Constants::API_URL) + Path;
            this->SetURL(NewURL.c_str());
            break;
        }
    }

    return this;
}
