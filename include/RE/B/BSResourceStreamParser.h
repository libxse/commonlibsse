#pragma once

#include "RE/B/BSResourceNiBinaryStream.h"
#include "RE/B/BSStreamParserData.h"

namespace RE
{
	class BSResourceStreamParser :
		public BSResourceNiBinaryStream,
		public BSStreamParserData
	{
	public:
		inline static constexpr auto RTTI{ RTTI_BSResourceStreamParser };
		inline static constexpr auto VTABLE{ VTABLE_BSResourceStreamParser };

		BSResourceStreamParser(const char* a_file) :
			BSResourceNiBinaryStream(a_file)
		{}

		virtual ~BSResourceStreamParser() = default;  // 00

		// override (BSStreamParserData)
		virtual bool            Begin() override { return good(); }    // 1:01
		virtual void            End() override {}                      // 1:02
		virtual NiBinaryStream* GetStream() override { return this; }  // 1:03
	};
}
