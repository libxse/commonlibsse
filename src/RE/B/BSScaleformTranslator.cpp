#include "RE/B/BSScaleformTranslator.h"

#include "RE/G/GFxWStringBuffer.h"

namespace RE
{
	void BSScaleformTranslator::GetCachedString(wchar_t** a_pOut, wchar_t* a_bufIn, std::uint32_t a_unused)
	{
		using func_t = decltype(&BSScaleformTranslator::GetCachedString);
		static REL::Relocation<func_t> func{ RELOCATION_ID(67844, 69188) };
		return func(a_pOut, a_bufIn, a_unused);
	}

	bool BSScaleformTranslator::Translate(const std::string& a_key, std::string& a_result)
	{
		if (!a_key.starts_with('$')) {
			return false;
		}

		// count braces to find what to replace
		std::string              key = a_key;
		std::vector<std::string> nested;

		auto nestOpen = a_key.find_first_of('{');
		if (nestOpen != std::string::npos) {
			auto nestLevel = 1;
			auto tokenStart = nestOpen + 1;
			for (auto i = tokenStart; i < key.length(); i++) {
				if (key[i] == '{') {
					nestLevel++;
					if (nestLevel == 1) {
						tokenStart = i + 1;
					}
				} else if (key[i] == '}') {
					nestLevel--;
					if (nestLevel == 0) {
						// Recursion
						auto        nestedKey = key.substr(tokenStart, i - tokenStart);
						std::string value = nestedKey;
						Translate(nestedKey, value);
						nested.push_back(value);
						key = key.substr(0, tokenStart) + key.substr(i, key.length() - i);
						i = tokenStart;
					}
				}
			}
		}

		// lookup translation
		std::wstring key_utf16{};
		REX::UTF8_TO_UTF16(key, key_utf16);

		RE::GFxWStringBuffer             result;
		RE::GFxTranslator::TranslateInfo translateInfo;
		translateInfo.key = key_utf16.c_str();
		translateInfo.result = std::addressof(result);

		this->Translate(std::addressof(translateInfo));
		if (result.empty()) {
			return false;
		}

		std::string result_utf8{};
		REX::UTF16_TO_UTF8(result.c_str(), result_utf8);

		// Replace tokens with nested translations from right to left
		auto pos = result_utf8.rfind("{}"s);
		while (pos != std::string::npos && !nested.empty()) {
			result_utf8 = result_utf8.replace(pos, 2, nested.back());
			nested.pop_back();
			pos = result_utf8.rfind("{}"s, pos);
		}

		a_result = result_utf8;
		return true;
	}
}
