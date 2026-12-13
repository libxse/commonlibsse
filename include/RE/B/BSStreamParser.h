#pragma once

#include "RE/B/BSStreamParserData.h"
#include "RE/N/NiBinaryStream.h"

namespace RE
{
	template <class T>
	class BSStreamParser
	{
	public:
		BSStreamParser(BSStreamParserData* a_data) :
			data(a_data)
		{
			if (const auto stream = a_data->GetStream()) {
				NiBinaryStream::BufferInfo info;
				stream->get_info(info);
				streamSizeInBytes = info.totalSize;
			}
		}

		// members
		T                   readBuffer[256]{};
		T*                  readPosition{ 0 };
		BSStreamParserData* data;
		std::uint32_t       streamSizeInBytes{ 0 };
	};
	static_assert(sizeof(BSStreamParser<char>) == 0x118);
	static_assert(sizeof(BSStreamParser<wchar_t>) == 0x218);
}
