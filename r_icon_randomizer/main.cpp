/*
*
*	code by Victor Laskin (victor.laskin@gmail.com)
*  rev 2 - 1bit color was added, fixes for bit mask
*
*
*
*	THIS SOFTWARE IS PROVIDED BY THE AUTHORS ``AS IS'' AND ANY EXPRESS
*	OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
*	WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
*	ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY
*	DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
*	DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
*	GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
*	INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER
*	IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
*	OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
*	IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*
*/

#define _AFXDLL


#include <stdio.h>
#include <vector>
#include <stdint.h>


#include <afx.h>
#include <afxwin.h>
#include <atlbase.h>


#include <olectl.h>

#include <Windows.h>
#pragma comment(lib, "oleaut32.lib")



#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable : 4996)


//https://vitiy.info/manual-decoding-of-ico-file-format-small-c-cross-platform-decoder-lib/
//https://stackoverflow.com/questions/2289894/how-can-i-save-hicon-to-an-ico-file
//https://duckduckgo.com/?q=C%2B%2B+create+ico+from+rgb&ia=web

#pragma pack(push)
#pragma pack(1)

// These next two structs represent how the icon information is stored
// in an ICO file.
typedef struct
{
	unsigned char bWidth;               // Width of the image
	unsigned char bHeight;              // Height of the image (times 2)
	unsigned char bColorCount;          // Number of colors in image (0 if >=8bpp)
	unsigned char bReserved;            // Reserved
	unsigned short wPlanes;              // Color Planes
	unsigned short wBitCount;            // Bits per pixel
	unsigned long dwBytesInRes;         // how many bytes in this resource?
	unsigned long dwImageOffset;        // where in the file is this image
} ICONDIRENTRY, *LPICONDIRENTRY;

typedef struct
{
	unsigned short      idReserved;   // Reserved
	unsigned short      idType;       // resource type (1 for icons)
	unsigned short      iconsCount;      // how many images?
									  //ICONDIRENTRY  idEntries[1]; // the entries for each image
} ICONDIR, *LPICONDIR;


// size - 40 bytes
//typedef struct {
//	unsigned long biSize;
//	unsigned long  biWidth;
//	unsigned long  biHeight;				// Icon Height (added height of XOR-Bitmap and AND-Bitmap)
//	unsigned short  biPlanes;
//	unsigned short  biBitCount;
//	unsigned long biCompression;
//	long biSizeImage;
//	unsigned long  biXPelsPerMeter;
//	unsigned long  biYPelsPerMeter;
//	unsigned long biClrUsed;
//	unsigned long biClrImportant;
//} BITMAPINFOHEADER, *PBITMAPINFOHEADER;

// 46 bytes
typedef struct {
	BITMAPINFOHEADER   icHeader;      		// DIB header
	unsigned long		icColors[1];   		// Color table (short 4 bytes) //RGBQUAD
	unsigned char            icXOR[1];      // DIB bits for XOR mask
	unsigned char            icAND[1];      // DIB bits for AND mask
} ICONIMAGE, *LPICONIMAGE;

#pragma pack(pop)
///////////////////////////////////////////////////////////////////////

//typedef struct
//{
//	WORD idReserved; // must be 0
//	WORD idType; // 1 = ICON, 2 = CURSOR
//	WORD idCount; // number of images (and ICONDIRs)
//
//				  // ICONDIR [1...n]
//				  // ICONIMAGE [1...n]
//
//} ICONHEADER;
//
////
//// An array of ICONDIRs immediately follow the ICONHEADER
////
//typedef struct
//{
//	BYTE bWidth;
//	BYTE bHeight;
//	BYTE bColorCount;
//	BYTE bReserved;
//	WORD wPlanes; // for cursors, this field = wXHotSpot
//	WORD wBitCount; // for cursors, this field = wYHotSpot
//	DWORD dwBytesInRes;
//	DWORD dwImageOffset; // file-offset to the start of ICONIMAGE
//
//} ICONDIR;
//
////
//// After the ICONDIRs follow the ICONIMAGE structures -
//// consisting of a BITMAPINFOHEADER, (optional) RGBQUAD array, then
//// the color and mask bitmap bits (all packed together
////
//typedef struct
//{
//	BITMAPINFOHEADER biHeader; // header for color bitmap (no mask header)
//							   //RGBQUAD rgbColors[1...n];
//							   //BYTE bXOR[1]; // DIB bits for color bitmap
//							   //BYTE bAND[1]; // DIB bits for mask bitmap
//
//} ICONIMAGE;
////////////////////////////////////////////////////////////////////////////////

bool DecodeIco(
	unsigned char* buffer,							//< input buffer data
	int size, 										//< size of buffer
	unsigned int & width, 							//< output - width
	unsigned int & height, 							//< output - height
	std::vector<unsigned char> & image,				//< output - image data
	int TargetIconIndex
)
{
	LPICONDIR icoDir = (LPICONDIR)buffer;

	//LOG << "ICO:" <<  icoDir->idReserved << " "<<  icoDir->idType << " "<<  icoDir->idCount << NL;
	int iconsCount = icoDir->iconsCount;

	if (icoDir->idReserved != 0) return false;
	if (icoDir->idType != 1) return false;
	if (iconsCount == 0) return false;
	if (iconsCount > 20) return false;

	unsigned char* cursor = buffer;
	cursor += 6;
	ICONDIRENTRY* dirEntry = (ICONDIRENTRY*)(cursor);

	int maxSize = 0;
	int offset = 0;
	for (int i = 0; i < iconsCount; i++)
	{
		int w = dirEntry->bWidth;
		int h = dirEntry->bHeight;
		int colorCount = dirEntry->bColorCount;
		int bitCount = dirEntry->wBitCount;


		if (TargetIconIndex == -1) {
			if (w * h > maxSize) // we choose icon with max resolution
			{
				width = w;
				height = h;
				offset = dirEntry->dwImageOffset;
				maxSize = w * h;
			}
		} else {
			if (TargetIconIndex == i)
			{
				width = w;
				height = h;
				offset = dirEntry->dwImageOffset;
				maxSize = w * h;
				break;
			}
		}
		//LOG << "Size:" << w << "x" << h << " bits:" << bitCount  << " colors: " << colorCount << " offset: " << (int)(dirEntry->dwImageOffset)  << " bytes: " << (int)(dirEntry->dwBytesInRes) << NL;
		dirEntry++;
	}

	if (offset == 0) return false;

	//LOG << "Offset: " << offset << NL;
	cursor = buffer;
	cursor += offset;


	ICONIMAGE* icon = (ICONIMAGE*)(cursor);
	

	//LOG << "BitmapInfo: Struct: " << (int)(icon->icHeader.biSize) << " Size: " << (int)(icon->icHeader.biWidth) << "x" << (int)(icon->icHeader.biHeight) << " Bytes: " << (int)(icon->icHeader.biSizeImage) << NL;
	//LOG << "BitmapInfo: Planes: " << (int)icon->icHeader.biPlanes << " bits: " << (int)icon->icHeader.biBitCount << " Compression: " << (int)icon->icHeader.biCompression << NL;
	int realBitsCount = (int)icon->icHeader.biBitCount;
	bool hasAndMask = (realBitsCount < 32) && (height != icon->icHeader.biHeight);

	cursor += 40;
	int numBytes = width * height * 4;
	image.resize(numBytes);

	// rgba + vertical swap
	if (realBitsCount == 32)
	{
		int shift;
		int shift2;
		for (int x = 0; x < width; x++)
			for (int y = 0; y < height; y++)
			{
				shift = 4 * (x + y * width);
				shift2 = 4 * (x + (height - y - 1) * width);
				image[shift] = cursor[shift2 + 2];
				image[shift + 1] = cursor[shift2 + 1];
				image[shift + 2] = cursor[shift2];
				image[shift + 3] = cursor[shift2 + 3];
			}
	}

	if (realBitsCount == 24)
	{
		int shift;
		int shift2;
		for (int x = 0; x < width; x++)
			for (int y = 0; y < height; y++)
			{
				shift = 4 * (x + y * width);
				shift2 = 3 * (x + (height - y - 1) * width);
				image[shift] = cursor[shift2 + 2];
				image[shift + 1] = cursor[shift2 + 1];
				image[shift + 2] = cursor[shift2];
				image[shift + 3] = 255;
			}
	}

	if (realBitsCount == 8)  /// 256 colors
	{
		// 256 color table
		unsigned char * colors = (unsigned char *)cursor;
		cursor += 256 * 4;
		int shift;
		int shift2;
		int index;
		for (int x = 0; x < width; x++)
			for (int y = 0; y < height; y++)
			{
				shift = 4 * (x + y * width);
				shift2 = (x + (height - y - 1) * width);
				index = 4 * cursor[shift2];

				image[shift] = colors[index + 2];
				image[shift + 1] = colors[index + 1];
				image[shift + 2] = colors[index];
				image[shift + 3] = 255;
			}
	}

	if (realBitsCount == 4)  /// 16 colors
	{
		// 16 color table
		unsigned char * colors = (unsigned char *)cursor;
		cursor += 16 * 4;
		int shift;
		int shift2;
		unsigned char index;
		for (int x = 0; x < width; x++)
			for (int y = 0; y < height; y++)
			{
				shift = 4 * (x + y * width);
				shift2 = (x + (height - y - 1) * width);
				index = cursor[shift2 / 2];
				if (shift2 % 2 == 0)
					index = (index >> 4) & 0xF;
				else
					index = index & 0xF;
				index *= 4;

				image[shift] = colors[index + 2];
				image[shift + 1] = colors[index + 1];
				image[shift + 2] = colors[index];
				image[shift + 3] = 255;
			}
	}

	if (realBitsCount == 1)  /// 2 colors
	{
		// 2 color table
		unsigned char * colors = (unsigned char *)cursor;
		cursor += 2 * 4;
		int shift;
		int shift2;
		unsigned char index;
		unsigned char bit;

		int boundary = width; //!!! 32 bit boundary (http://www.daubnet.com/en/file-format-ico)
		while (boundary % 32 != 0) boundary++;

		for (int x = 0; x < width; x++)
			for (int y = 0; y < height; y++)
			{
				shift = 4 * (x + y * width);
				shift2 = (x + (height - y - 1) * boundary);
				index = cursor[shift2 / 8];

				// select 1 bit only
				bit = 7 - (x % 8);
				index = (index >> bit) & 0x01;
				index *= 4;

				image[shift] = colors[index + 2];
				image[shift + 1] = colors[index + 1];
				image[shift + 2] = colors[index];
				image[shift + 3] = 255;
			}
	}

	// Read AND mask after base color data - 1 BIT MASK
	if (hasAndMask)
	{
		int shift;
		int shift2;
		unsigned char bit;
		int mask;

		int boundary = width * realBitsCount; //!!! 32 bit boundary (http://www.daubnet.com/en/file-format-ico)
		while (boundary % 32 != 0) boundary++;
		cursor += boundary * height / 8;

		boundary = width;
		while (boundary % 32 != 0) boundary++;

		for (int y = 0; y < height; y++)
			for (int x = 0; x < width; x++)
			{
				shift = 4 * (x + y * width) + 3;
				bit = 7 - (x % 8);
				shift2 = (x + (height - y - 1) * boundary) / 8;
				mask = (0x01 & ((unsigned char)cursor[shift2] >> bit));
				//LOG << "Bit: " << bit << "Value: " << mask << " from byte: " << cursor[shift2] << " row: " << y << " index:" << shift2 << NL;
				image[shift] *= 1 - mask;

			}
	}

	return true;
}


int CreateIcon(unsigned char* buffer, int size_buf) {
	if (size_buf < sizeof(LPICONDIR)) {
		return -1;
	}

	LPICONDIR icoDir = (LPICONDIR)buffer;

	icoDir->idType = 1;
	icoDir->idReserved = 0;
	icoDir->iconsCount = 0;

	return sizeof(LPICONDIR);
}

bool EncodeIco(
	unsigned char* buffer,							///< input buffer data
	int & ico_size,
	int size_buf, 										///< size of buffer
	unsigned int width, 							///< input - width
	unsigned int height, 							///< input - height
	std::vector<unsigned char> & image				///< input - image data
)
{

	LPICONDIR icoDir = (LPICONDIR)buffer;

	//LOG << "ICO:" <<  icoDir->idReserved << " "<<  icoDir->idType << " "<<  icoDir->idCount << NL;
	int iconsCount = icoDir->iconsCount;

	if (icoDir->idReserved != 0) return false;
	if (icoDir->idType != 1) return false;

	if (iconsCount > 20) return false;


	icoDir->iconsCount++;

	unsigned char* cursor = buffer;
	cursor += sizeof(LPICONDIR);
	ICONDIRENTRY* dirEntry = (ICONDIRENTRY*)(cursor);

	int offset = (((unsigned char*)(dirEntry + 1)) - buffer);
	int last_ico_end = offset;
	for (int i = 0; i < iconsCount; i++)
	{
		dirEntry->dwImageOffset += sizeof(ICONDIRENTRY);
		offset = dirEntry->dwImageOffset;
		last_ico_end = offset + dirEntry->dwBytesInRes;

		//LOG << "Size:" << w << "x" << h << " bits:" << bitCount  << " colors: " << colorCount << " offset: " << (int)(dirEntry->dwImageOffset)  << " bytes: " << (int)(dirEntry->dwBytesInRes) << NL;
		dirEntry++;
	}
	if ((ico_size + sizeof(ICONDIRENTRY)) > size_buf)
		return false;
	memmove(dirEntry + 1, dirEntry, ico_size - (((unsigned char*)dirEntry) - buffer));

	ico_size += sizeof(ICONDIRENTRY);

	dirEntry->bColorCount = 0;
	dirEntry->bHeight = height;
	dirEntry->bWidth = width;
	dirEntry->dwImageOffset = last_ico_end;
	dirEntry->wBitCount = 32;
	dirEntry->bReserved = 0;
	dirEntry->wPlanes = 0;
	dirEntry->dwBytesInRes = image.size() + sizeof(BITMAPINFOHEADER);

	//dirEntry->wPlanes

	//LOG << "Offset: " << offset << NL;
	cursor = buffer;
	cursor += last_ico_end;


	ICONIMAGE* icon = (ICONIMAGE*)(cursor);

	icon->icHeader.biClrImportant = 0;
	icon->icHeader.biSizeImage = 0;
	icon->icHeader.biClrUsed = 0;
	icon->icHeader.biXPelsPerMeter = 0;
	icon->icHeader.biYPelsPerMeter = 0;
	icon->icHeader.biCompression = 0;

	icon->icHeader.biBitCount = 32;
	icon->icHeader.biPlanes = 0;
	icon->icHeader.biHeight = width + height;
	icon->icHeader.biWidth = width;
	icon->icHeader.biSize = sizeof(BITMAPINFOHEADER);

	

	//LOG << "BitmapInfo: Struct: " << (int)(icon->icHeader.biSize) << " Size: " << (int)(icon->icHeader.biWidth) << "x" << (int)(icon->icHeader.biHeight) << " Bytes: " << (int)(icon->icHeader.biSizeImage) << NL;
	//LOG << "BitmapInfo: Planes: " << (int)icon->icHeader.biPlanes << " bits: " << (int)icon->icHeader.biBitCount << " Compression: " << (int)icon->icHeader.biCompression << NL;
	//int realBitsCount = (int)icon->icHeader.biBitCount;
	//bool hasAndMask = (realBitsCount < 32) && (height != icon->icHeader.biHeight);

	ico_size += sizeof(BITMAPINFOHEADER);
	cursor += sizeof(BITMAPINFOHEADER);
	int numBytes = width * height * 4;

	ico_size += numBytes;
	// rgba + vertical swap

		int shift;
		int shift2;
		for (int x = 0; x < width; x++)
			for (int y = 0; y < height; y++)
			{
				shift = 4 * (x + y * width);
				shift2 = 4 * (x + (height - y - 1) * width);
				cursor[shift2 + 2] = image[shift];
				cursor[shift2 + 1] = image[shift + 1];
				cursor[shift2] = image[shift + 2];
				cursor[shift2 + 3] = image[shift + 3];
			}
		return true;
	//if (realBitsCount == 24)
	//{
	//	int shift;
	//	int shift2;
	//	for (int x = 0; x < width; x++)
	//		for (int y = 0; y < height; y++)
	//		{
	//			shift = 4 * (x + y * width);
	//			shift2 = 3 * (x + (height - y - 1) * width);
	//			image[shift] = cursor[shift2 + 2];
	//			image[shift + 1] = cursor[shift2 + 1];
	//			image[shift + 2] = cursor[shift2];
	//			image[shift + 3] = 255;
	//		}
	//}

	//if (realBitsCount == 8)  /// 256 colors
	//{
	//	// 256 color table
	//	unsigned char * colors = (unsigned char *)cursor;
	//	cursor += 256 * 4;
	//	int shift;
	//	int shift2;
	//	int index;
	//	for (int x = 0; x < width; x++)
	//		for (int y = 0; y < height; y++)
	//		{
	//			shift = 4 * (x + y * width);
	//			shift2 = (x + (height - y - 1) * width);
	//			index = 4 * cursor[shift2];

	//			image[shift] = colors[index + 2];
	//			image[shift + 1] = colors[index + 1];
	//			image[shift + 2] = colors[index];
	//			image[shift + 3] = 255;
	//		}
	//}

	//if (realBitsCount == 4)  /// 16 colors
	//{
	//	// 16 color table
	//	unsigned char * colors = (unsigned char *)cursor;
	//	cursor += 16 * 4;
	//	int shift;
	//	int shift2;
	//	unsigned char index;
	//	for (int x = 0; x < width; x++)
	//		for (int y = 0; y < height; y++)
	//		{
	//			shift = 4 * (x + y * width);
	//			shift2 = (x + (height - y - 1) * width);
	//			index = cursor[shift2 / 2];
	//			if (shift2 % 2 == 0)
	//				index = (index >> 4) & 0xF;
	//			else
	//				index = index & 0xF;
	//			index *= 4;

	//			image[shift] = colors[index + 2];
	//			image[shift + 1] = colors[index + 1];
	//			image[shift + 2] = colors[index];
	//			image[shift + 3] = 255;
	//		}
	//}

	//if (realBitsCount == 1)  /// 2 colors
	//{
	//	// 2 color table
	//	unsigned char * colors = (unsigned char *)cursor;
	//	cursor += 2 * 4;
	//	int shift;
	//	int shift2;
	//	unsigned char index;
	//	unsigned char bit;

	//	int boundary = width; //!!! 32 bit boundary (http://www.daubnet.com/en/file-format-ico)
	//	while (boundary % 32 != 0) boundary++;

	//	for (int x = 0; x < width; x++)
	//		for (int y = 0; y < height; y++)
	//		{
	//			shift = 4 * (x + y * width);
	//			shift2 = (x + (height - y - 1) * boundary);
	//			index = cursor[shift2 / 8];

	//			// select 1 bit only
	//			bit = 7 - (x % 8);
	//			index = (index >> bit) & 0x01;
	//			index *= 4;

	//			image[shift] = colors[index + 2];
	//			image[shift + 1] = colors[index + 1];
	//			image[shift + 2] = colors[index];
	//			image[shift + 3] = 255;
	//		}
	//}

	//// Read AND mask after base color data - 1 BIT MASK
	//if (hasAndMask)
	//{
	//	int shift;
	//	int shift2;
	//	unsigned char bit;
	//	int mask;

	//	int boundary = width * realBitsCount; //!!! 32 bit boundary (http://www.daubnet.com/en/file-format-ico)
	//	while (boundary % 32 != 0) 
	//		boundary++;
	//	cursor += boundary * height / 8;

	//	boundary = width;
	//	while (boundary % 32 != 0) boundary++;

	//	for (int y = 0; y < height; y++)
	//		for (int x = 0; x < width; x++)
	//		{
	//			shift = 4 * (x + y * width) + 3;
	//			bit = 7 - (x % 8);
	//			shift2 = (x + (height - y - 1) * boundary) / 8;
	//			mask = (0x01 & ((unsigned char)cursor[shift2] >> bit));
	//			//LOG << "Bit: " << bit << "Value: " << mask << " from byte: " << cursor[shift2] << " row: " << y << " index:" << shift2 << NL;
	//			image[shift] *= 1 - mask;

	//		}
	//}

	return true;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////

static HICON CreateIconFromBytes(/*HDC DC,*/ int width, int height, uint32_t* bytes) {
	HICON hIcon = NULL;

	ICONINFO iconInfo = {
		TRUE, // fIcon, set to true if this is an icon, set to false if this is a cursor
		NULL, // xHotspot, set to null for icons
		NULL, // yHotspot, set to null for icons
		NULL, // Monochrome bitmap mask, set to null initially
		NULL  // Color bitmap mask, set to null initially
	};

	uint32_t* rawBitmap = new uint32_t[width * height];

	ULONG uWidth = (ULONG)width;
	ULONG uHeight = (ULONG)height;
	uint32_t* bitmapPtr = rawBitmap;
	for (ULONG y = 0; y < uHeight; y++) {
		for (ULONG x = 0; x < uWidth; x++) {
			// Bytes are expected to be in RGB order (8 bits each)
			// Swap G and B bytes, so that it is in BGR order for windows
			uint32_t byte = bytes[x + y * width];
			uint8_t A = (byte & 0xff000000) >> 24;
			uint8_t R = (byte & 0xff0000) >> 16;
			uint8_t G = (byte & 0xff00) >> 8;
			uint8_t B = (byte & 0xff);

			std::swap(R, B);
			*bitmapPtr = (((uint32_t)A) << 24) | (((uint32_t)R) << 16) | (((uint32_t)G) << 8) | ((uint32_t)B);
			bitmapPtr++;
		}
	}

	iconInfo.hbmColor = CreateBitmap(width, height, 1, 32, rawBitmap);
	if (iconInfo.hbmColor) {
		iconInfo.hbmMask = CreateBitmap(width, height, 1, 1, 0); //= CreateCompatibleBitmap(DC, width, height);
		if (iconInfo.hbmMask) {
			hIcon = CreateIconIndirect(&iconInfo);
			if (hIcon == NULL) {
				return NULL;
				//Log::Warning("Failed to create icon.");
			}
			DeleteObject(iconInfo.hbmMask);
		}
		else {
			return NULL;
			//Log::Warning("Failed to create color mask.");
		}
		DeleteObject(iconInfo.hbmColor);
	}
	else {
		return NULL;
		//Log::Warning("Failed to create bitmap mask.");
	}

	delete[] rawBitmap;

	return hIcon;
}

//
//HICON CreateIconFromBytes(COLORREF iconColor, int width, int height)
//{
//	HICON hIcon = 0;
//
//	ICONINFO ii = { TRUE };
//
//	ULONG n = width * height;
//
//	if (PULONG lpBits = new ULONG[n])
//	{
//		PULONG p = lpBits;
//
//		ULONG x, y = height, t;
//		do
//		{
//			x = width, t = --y << 8;
//			do
//			{
//				*p++ = iconColor | ((t * --x) / n << 24);
//			} while (x);
//
//		} while (y);
//
//		if (ii.hbmColor = CreateBitmap(width, height, 1, 32, lpBits))
//		{
//			if (ii.hbmMask = CreateBitmap(width, height, 1, 1, 0))
//			{
//				hIcon = CreateIconIndirect(&ii);
//
//				DeleteObject(ii.hbmMask);
//			}
//
//			DeleteObject(ii.hbmColor);
//		}
//
//		delete[] lpBits;
//	}
//
//	return hIcon;
//}


HRESULT SaveIcon(HICON hIcon, const wchar_t* path) {
	// Create the IPicture intrface
	PICTDESC desc = { sizeof(PICTDESC) };
	desc.picType = PICTYPE_ICON;
	desc.icon.hicon = hIcon;
	IPicture* pPicture = 0;
	HRESULT hr = OleCreatePictureIndirect(&desc, IID_IPicture, FALSE, (void**)&pPicture);
	if (FAILED(hr)) return hr;

	// Create a stream and save the image
	IStream* pStream = 0;
	CreateStreamOnHGlobal(0, TRUE, &pStream);
	LONG cbSize = 0;
	hr = pPicture->SaveAsFile(pStream, TRUE, &cbSize);

	// Write the stream content to the file
	if (!FAILED(hr)) {
		HGLOBAL hBuf = 0;
		GetHGlobalFromStream(pStream, &hBuf);
		void* buffer = GlobalLock(hBuf);
		HANDLE hFile = CreateFileW(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0);
		if (!hFile) hr = HRESULT_FROM_WIN32(GetLastError());
		else {
			DWORD written = 0;
			WriteFile(hFile, buffer, cbSize, &written, 0);
			CloseHandle(hFile);
		}
		GlobalUnlock(buffer);
	}
	// Cleanup
	pStream->Release();
	pPicture->Release();
	return hr;

}

bool SaveIcon(HICON hIcon, int nColorBits, const wchar_t* szPath)
{
	ASSERT(nColorBits == 4 || nColorBits == 8 || nColorBits == 24 || nColorBits == 32);

	struct ICONDIRENTRY
	{
		UCHAR nWidth;
		UCHAR nHeight;
		UCHAR nNumColorsInPalette; // 0 if no palette
		UCHAR nReserved; // should be 0
		WORD nNumColorPlanes; // 0 or 1
		WORD nBitsPerPixel;
		ULONG nDataLength; // length in bytes
		ULONG nOffset; // offset of BMP or PNG data from beginning of file
	};

	class CGdiHandle
	{
	public:
		CGdiHandle(HGDIOBJ handle) : m_handle(handle) {};
		~CGdiHandle() { DeleteObject(m_handle); };
	private:
		HGDIOBJ m_handle;
	};


	if (offsetof(ICONDIRENTRY, nOffset) != 12)
	{
		return false;
	}

	CDC dc;
	dc.Attach(::GetDC(NULL)); // ensure that DC is released when function ends

							  // Open file for writing:
	
	CFile file;
	if (!file.Open(szPath, CFile::modeWrite | CFile::modeCreate))
	{
		return false;
	}

	// Write header:

	UCHAR icoHeader[6] = { 0, 0, 1, 0, 1, 0 }; // ICO file with 1 image
	file.Write(&icoHeader, sizeof(icoHeader));

	// Get information about icon:
	ICONINFO iconInfo;
	GetIconInfo(hIcon, &iconInfo);
	CGdiHandle handle1(iconInfo.hbmColor), handle2(iconInfo.hbmMask); // free bitmaps when function ends
	BITMAPINFO bmInfo = { 0 };
	bmInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmInfo.bmiHeader.biBitCount = 0;    // don't get the color table     
	if (!GetDIBits(dc, iconInfo.hbmColor, 0, 0, NULL, &bmInfo, DIB_RGB_COLORS))
	{
		return false;
	}

	// Allocate size of bitmap info header plus space for color table:
	int nBmInfoSize = sizeof(BITMAPINFOHEADER);
	if (nColorBits < 24)
	{
		nBmInfoSize += sizeof(RGBQUAD) * (int)(1 << nColorBits);
	}

	CAutoVectorPtr<UCHAR> bitmapInfo;
	bitmapInfo.Allocate(nBmInfoSize);
	BITMAPINFO* pBmInfo = (BITMAPINFO*)(UCHAR*)bitmapInfo;
	memcpy(pBmInfo, &bmInfo, sizeof(BITMAPINFOHEADER));

	// Get bitmap data:
	ASSERT(bmInfo.bmiHeader.biSizeImage != 0);
	CAutoVectorPtr<UCHAR> bits;
	bits.Allocate(bmInfo.bmiHeader.biSizeImage);
	pBmInfo->bmiHeader.biBitCount = nColorBits;
	pBmInfo->bmiHeader.biCompression = BI_RGB;
	if (!GetDIBits(dc, iconInfo.hbmColor, 0, bmInfo.bmiHeader.biHeight, (UCHAR*)bits, pBmInfo, DIB_RGB_COLORS))
	{
		return false;
	}

	// Get mask data:
	BITMAPINFO maskInfo = { 0 };
	maskInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	maskInfo.bmiHeader.biBitCount = 0;  // don't get the color table     
	if (!GetDIBits(dc, iconInfo.hbmMask, 0, 0, NULL, &maskInfo, DIB_RGB_COLORS))
	{
		return false;
	}
	ASSERT(maskInfo.bmiHeader.biBitCount == 1);
	CAutoVectorPtr<UCHAR> maskBits;
	maskBits.Allocate(maskInfo.bmiHeader.biSizeImage);
	CAutoVectorPtr<UCHAR> maskInfoBytes;
	maskInfoBytes.Allocate(sizeof(BITMAPINFO) + 2 * sizeof(RGBQUAD));
	BITMAPINFO* pMaskInfo = (BITMAPINFO*)(UCHAR*)maskInfoBytes;
	memcpy(pMaskInfo, &maskInfo, sizeof(maskInfo));
	if (!GetDIBits(dc, iconInfo.hbmMask, 0, maskInfo.bmiHeader.biHeight, (UCHAR*)maskBits, pMaskInfo, DIB_RGB_COLORS))
	{
		return false;
	}

	// Write directory entry:
	ICONDIRENTRY dir;
	dir.nWidth = (UCHAR)pBmInfo->bmiHeader.biWidth;
	dir.nHeight = (UCHAR)pBmInfo->bmiHeader.biHeight;
	dir.nNumColorsInPalette = (nColorBits == 4 ? 16 : 0);
	dir.nReserved = 0;
	dir.nNumColorPlanes = 0;
	dir.nBitsPerPixel = pBmInfo->bmiHeader.biBitCount;
	dir.nDataLength = pBmInfo->bmiHeader.biSizeImage + pMaskInfo->bmiHeader.biSizeImage + nBmInfoSize;
	dir.nOffset = sizeof(dir) + sizeof(icoHeader);
	file.Write(&dir, sizeof(dir));

	// Write DIB header (including color table):
	int nBitsSize = pBmInfo->bmiHeader.biSizeImage;
	pBmInfo->bmiHeader.biHeight *= 2; // because the header is for both image and mask
	pBmInfo->bmiHeader.biCompression = 0;
	pBmInfo->bmiHeader.biSizeImage += pMaskInfo->bmiHeader.biSizeImage; // because the header is for both image and mask
	file.Write(&pBmInfo->bmiHeader, nBmInfoSize);

	// Write image data:
	file.Write((UCHAR*)bits, nBitsSize);

	// Write mask data:
	file.Write((UCHAR*)maskBits, pMaskInfo->bmiHeader.biSizeImage);

	file.Close();

	return true;
}




//// Test program for SaveIcon() function.
////
//// Usage: first argument is input ICO file (must be 32x32 pixels); second argument is output ICO file
////
//int _tmain(int argc, _TCHAR* argv[])
//{
//	ASSERT(argc == 3);
//
//	// Load a 32x32 icon:
//	HICON hIcon = (HICON)LoadImage(0, argv[1], IMAGE_ICON, 32, 32, LR_LOADFROMFILE | LR_CREATEDIBSECTION);
//	ASSERT(hIcon != NULL);
//
//	// Save with 24-bits colors:
//	if (!SaveIcon(hIcon, 24, argv[2]))
//	{
//		_ftprintf(stderr, _T("Error: saving icon to %s failed"), argv[2]);
//		return EXIT_FAILURE;
//	}
//
//	return EXIT_SUCCESS;
//}


///////////////////////////////////////////////////////////////////////////////////////////

int main() {

	uint8_t rnd = 10;

	srand((unsigned int)(__rdtsc() & 0x00000000ffffffffull));

	int Argc = 0;
	LPWSTR* Args = CommandLineToArgvW(GetCommandLineW(), &Argc);
	wchar_t* InputFile = NULL, *OutputFile = NULL;
	int CurInputFile = 1;

	if (Argc <= 1) {
	lblHelp:
		printf(
			"Usage: <program name> [-r <randomize level>] input_ico_file output_ico_file\n"
			"Randomize icon.\n"
			" Options:\n"
			" -r <randomize level> Level randomize(default 10)\n"
		);
		return 1;
	}

	
	for (int i = 1; i < Argc; i++) {
		if (wcscmp(Args[i], L"-r") == 0) {
			i++;
			if (i >= Argc) {
				printf("Invalid argument\n");
				goto lblHelp;
			}
			int r = 10;
			swscanf(Args[i], L"%i", &r);
			rnd = r;
		}
		else {
			if (CurInputFile) {//input_ico_file
				CurInputFile = 0; 
				InputFile = Args[i];
			} else {
				OutputFile = Args[i];
			}
		}
	}

	if (InputFile == NULL) {
		printf("Input file not input\n");
		goto lblHelp;
	}
	if (OutputFile == NULL) {
		printf("Output file not input\n");
		goto lblHelp;
	}

	FILE* Ico = _wfopen(InputFile, L"rb");
	if (Ico == NULL)
	{
		printf("Error: not readed ico\n");
		return 1;
	}
	fseek(Ico, 0, SEEK_END);

	long IcoSize = ftell(Ico);

	fseek(Ico, 0, SEEK_SET);
	unsigned char* c = (unsigned char*)malloc(IcoSize);

	fread(c, 1, IcoSize, Ico);
	fclose(Ico);
	unsigned int width, height;
	std::vector<unsigned char> image;
	if (!DecodeIco(c, IcoSize, width, height, image, -1)) {
		printf("Error: invalid ico format\n");
		return 1;
	}

	for (ULONG y = 0; y < height; y++) {
		for (ULONG x = 0; x < width; x++) {

			uint32_t byte = ((uint32_t*)image.data())[x + y * width];
			uint8_t A = (byte & 0xff000000) >> 24;
			uint8_t R = (byte & 0xff0000) >> 16;
			uint8_t G = (byte & 0xff00) >> 8;
			uint8_t B = (byte & 0xff);

			if(R < rnd)
				R = R + (uint8_t)(rand() % rnd);
			else if(R > (256u - rnd))
				R = R - (uint8_t)(rand() % rnd);
			else
				R = (uint8_t)((char)R + ((char)(rnd / 2) - (char)(rand() % rnd)));

			if (G < rnd)
				G = G + (uint8_t)(rand() % rnd);
			else if (G > (256u - rnd))
				G = G - (uint8_t)(rand() % rnd);
			else
				G = (uint8_t)((char)G + ((char)(rnd / 2) - (char)(rand() % rnd)));

			if (B < rnd)
				B = B + (uint8_t)(rand() % rnd);
			else if (B > (256u - rnd))
				B = B - (uint8_t)(rand() % rnd);
			else
				B = (uint8_t)((char)B + ((char)(rnd / 2) - (char)(rand() % rnd)));
			
			((uint32_t*)image.data())[x + y * width] = (((uint32_t)A) << 24) | (((uint32_t)R) << 16) | (((uint32_t)G) << 8) | ((uint32_t)B);
		}
	}


	HICON hIcon = CreateIconFromBytes(width, height, (uint32_t*)image.data());
	if (hIcon == NULL) {
		printf("Error: not create ico\n");
		return 1;
	}

	//COLORREF ClRef = RGB(255, 0, 0);

	//HICON hIcon = CreateIconFromBytes(ClRef, width, height);


	//HICON hIcon = (HICON)LoadImageW(NULL, L"C:\\Users\\I\\Desktop\\11.ico", IMAGE_ICON, 0, 0, LR_LOADFROMFILE);

	//int LstErr = GetLastError();

	//SaveIcon(hIcon, L"C:\\Users\\I\\Desktop\\11_new.ico");

	if (!SaveIcon(hIcon, 32, OutputFile)) {
		printf("Error: cannot save icon\n");
		return 1;
	}


	//unsigned char* NewIco = (unsigned char*)malloc(1024 * 1024 * 1); //1 mb

	//int NewIcoSize = CreateIcon(NewIco, 1024 * 1024 * 1);

	//EncodeIco(NewIco, NewIcoSize, 1024 * 1024 * 1, width, height, image);

	//FILE* Ico2 = fopen("C:\\Users\\I\\Desktop\\11_new.ico", "wb");
	//fwrite(image.data(), 1, NewIcoSize, Ico2);
	//fclose(Ico2);

	//unsigned char* v = image.data();
	//int yy = 0;

	return 0;
}


