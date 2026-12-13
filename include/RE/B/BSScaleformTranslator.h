#pragma once

#include "RE/B/BSResourceStreamParser.h"
#include "RE/B/BSStreamParser.h"
#include "RE/B/BSTranslator.h"
#include "RE/G/GFxTranslator.h"
#include "RE/M/Misc.h"
#include "RE/S/Setting.h"

namespace RE
{
	class BSScaleformTranslator :
		public GFxTranslator
	{
	public:
		inline static constexpr auto RTTI = RTTI_BSScaleformTranslator;
		inline static constexpr auto VTABLE = VTABLE_BSScaleformTranslator;

		~BSScaleformTranslator() override;  // 00

		// override (GFxTranslator)
		void Translate(TranslateInfo* a_translateInfo) override;  // 02

		static void GetCachedString(wchar_t** a_pOut, wchar_t* a_bufIn, std::uint32_t a_unused);

		void AddTranslations(BSStreamParser<wchar_t>* a_parser)
		{
			using func_t = void (*)(BSScaleformTranslator*, BSStreamParser<wchar_t>*);
			static REL::Relocation<func_t> func{ RELOCATION_ID(0, 84657) };
			func(this, a_parser);
		}

		void AddTranslationsFile(const char* a_file)
		{
			BSResourceStreamParser  parserResource(a_file);
			BSStreamParser<wchar_t> parser(&parserResource);
			AddTranslations(&parser);
		}

		void AddTranslationsMod(const char* a_name)
		{
			const auto setting = GetINISetting("sLanguage:General");
			const auto language = setting ? setting->GetString() : "EN";
			const auto path = std::format("Interface\\Translations\\{}_{}.txt", a_name, language);
			AddTranslationsFile(path.c_str());
		}

		bool Translate(const std::string& a_key, std::string& a_result);

		// members
		BSTranslator translator;  // 0x20
	};
	static_assert(sizeof(BSScaleformTranslator) == 0x50);
}
