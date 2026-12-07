module;
#include <SDL3/SDL.h>

export module Platform.PlatformSDL3.PlatformFilesSDL3;

import std;
import Core.String;
import Core.String.StringGeneralMemoryUtility;
import Core.Logging;
import Core.Functional.Function;
import Core.MemoryManagement.GeneralMemoryManager;
import Platform.PlatformFiles;

namespace forge
{
	export class PlatformFilesSDL3 : public PlatformFiles
	{
	public:
	
		char8_t* openTextFile(const char8_t *filePath) override
		{
			const char *filePathCStyleString = reinterpret_cast<const char*>(filePath);

			SDL_PathInfo pathInfo;
			if (SDL_GetPathInfo(filePathCStyleString, &pathInfo) != true) {
				SDL_Log("Could not get the path info for the path %s. SDL error : %s", filePathCStyleString, SDL_GetError());
				return nullptr;
			}

			if (pathInfo.type != SDL_PATHTYPE_FILE) {
				SDL_Log("The path %s does not represent a file", filePathCStyleString);
				return nullptr;
			}
			
			std::size_t fileStringCodeUnitCount;
			char8_t *fileString = static_cast<char8_t*>(SDL_LoadFile(filePathCStyleString, &fileStringCodeUnitCount));
			if (fileString == NULL) {
				SDL_Log("Could open the text file %s. SDL error : %s", filePathCStyleString, SDL_GetError());
				return nullptr;
			}
			++fileStringCodeUnitCount;

			char8_t *fileStringCopy = GeneralMemoryManager::getInstance().allocateArray<char8_t>(fileStringCodeUnitCount);
			stringCopy(fileString, fileStringCopy);
			SDL_free(fileString);
			return fileStringCopy;
		}
	};
}