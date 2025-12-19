#define _CRT_SECURE_NO_WARNINGS
#include"Array.h"
#include"PicReader.h"
#include "FastPrinter.h"
#include<windows.h>
#include <thread>
#include<conio.h>
#pragma comment(lib,"winmm.lib")
static const HANDLE __hout = GetStdHandle(STD_OUTPUT_HANDLE);		//取标准输出设备对应的句柄
//#define PRE //如果图片没有转换成txt文件，定义这个宏，否则不定义.定义完之后运行依次，等待整个预处理视频播放完毕之后退出，然后注释掉这个宏，再次运行即可播放视频

/*
* 
*	下面是你需要修改的参数 
*/
//替换这些量可以转换不同的视频
#define OLD_PREFIX "hhddd"  //当前文件夹下的文件名前缀，无需修改
#define NEW_PREFIX "yctf"  //新文件名前缀，用于替换，换成新视频之后需要修改！！！
#define ROWS 352       //视频帧数，需要修改！！！
#define X_MAG 4  //X方向缩小倍数，需要修改！！！
#define Y_MAG (2*X_MAG)  //Y方向缩小倍数，随X方向缩小倍数变化而变化，无需修改
#define GRAPHSIZE 720*1280  //视频帧大小，提取完视频之后进行修改！！！
#define COLS (GRAPHSIZE/X_MAG/Y_MAG)  //字符画视频帧大小，随原视频帧大小和缩小倍数变化而变化，无需修改
#define FONTSIZE 3  //字体大小，根据需求进行修改
#define VEDIOPATH "video"  //视频图片以及音频所在文件夹名，可以修改
#define TEMPTXT "temptxt"  //临时字符画文本文件夹名,可以修改
const double frameRate = 29.0;//视频帧率，需要修改！！！
/*
*  END
*/

char drawChar[30] = { 'M','N','H','Q','$','O','C','?','7','>','!',':','-',';','.' };//基础字符
// 将 `const char*` 转换为 `wchar_t*`
const wchar_t* toWchar(const char* str)
{
	static wchar_t wbuffer[256];  // 静态缓冲区
	size_t len = std::mbstowcs(wbuffer, str, 256);
	if (len == static_cast<size_t>(-1)) {
		return nullptr; // 转换失败，返回空指针
	}
	return wbuffer;
}

char videoChar[ROWS][COLS] = { 0 };
//计算灰度值对应的字符
char Gray2Str(int gray)
{
	return drawChar[gray / 17];
}

//清屏
static void cct_cls(void)
{
	COORD coord = { 0, 0 };
	CONSOLE_SCREEN_BUFFER_INFO binfo; /* to get buffer info */
	DWORD num;
	GetConsoleScreenBufferInfo(__hout, &binfo);
	FillConsoleOutputCharacter(__hout, (TCHAR)' ', binfo.dwSize.X * binfo.dwSize.Y, coord, &num);
	FillConsoleOutputAttribute(__hout, binfo.wAttributes, binfo.dwSize.X * binfo.dwSize.Y, coord, &num);
	SetConsoleCursorPosition(__hout, coord);
	return;
}

//根据FastPrinter的数据，获取字符画
void GetStrPic(FastPrinter& printer, char* buffer, int pic_x, int pic_y) {
	char* dataBuffer = buffer;
	BYTE* frontColorBuffer = new BYTE[pic_x * pic_y * 3];
	BYTE* backColorBuffer = new BYTE[pic_x * pic_y * 3];
	printer.cleanSrceen();//清屏
	for (int i = 0; i < pic_x * pic_y; i++)//设置背景色为白，前景色为黑
	{
		frontColorBuffer[i * 3] = 0;
		frontColorBuffer[i * 3 + 1] = 0;
		frontColorBuffer[i * 3 + 2] = 0;
		backColorBuffer[i * 3] = 255;
		backColorBuffer[i * 3 + 1] = 255;
		backColorBuffer[i * 3 + 2] = 255;
	}
	printer.setData(dataBuffer, frontColorBuffer, backColorBuffer);//设置数据
	printer.draw(true);//绘制
	delete[] frontColorBuffer;
	delete[] backColorBuffer;
}

//将RGB图像转换为灰度图像
void RGB2Gray(Array& gray, Array array, const UINT pic_x, const UINT pic_y)
{
	gray.axisNum = 2;
	gray.nowAxis = 0;
	gray.issubmatrix = false;
	gray.size = pic_x * pic_y;
	gray.index = 0;
	if (gray.data == nullptr)
		gray.data = new int[pic_x * pic_y];
	gray.shape[0] = pic_y;
	gray.shape[1] = pic_x;

	for (UINT i = 0; i < pic_y; i++)
	{
		for (UINT j = 0; j < pic_x; j++)
		{
			int c1, c2, c3;
			c1 = (int)(array[i][j][0]) * 306;
			c2 = (int)(array[i][j][1]) * 601;
			c3 = (int)(array[i][j][2]) * 116;
			int num = (c1 + c2 + c3 + 500) >> 10;
			gray[i][j] = num;
		}
	}
}

//展示图片
void showStrPic(const char* photoName, int isBig = 0)
{
	PicReader reader;
	reader.readPic(photoName);
	UINT x, y;
	Array picRGB;
	picRGB.issubmatrix = false;
	reader.getData(x, y, picRGB);
	Array picGray;
	RGB2Gray(picGray, picRGB, x, y);

	size_t cnt = 0;

	const int StandSize = 200;
	const int charSize = 4;

	switch (x / StandSize)
	{
		case 0://小图
			{
				char* buffer = new char[x * 2 * y];
				int buffersize = x * 2 * y;
				for (size_t i = 0; i < y; i++)
				{
					for (size_t j = 0; j < x; j++)
					{
						char temp = Gray2Str((int)picGray[(int)i][(int)j]);
						buffer[cnt++] = temp;
						buffer[cnt++] = temp;
					}
				}
				FastPrinter printer(x * 2, y, charSize * 2 + isBig);
				printer.cleanSrceen();
				GetStrPic(printer, buffer, 2 * x, y);
				getchar();
				delete[] buffer;
			}
			break;
		case 1://中图
			{
				char* buffer = new char[x * ((y + 1) / 2)];
				int buffersize = ((y + 1) / 2) * x;
				for (size_t i = 0; i + 1 < y; i += 2)
				{
					for (size_t j = 0; j < x; j += 1)
					{
						buffer[cnt++] = Gray2Str((int)picGray[(int)i][(int)j]);
					}
				}
				FastPrinter printer(x, (y + 1) / 2, charSize + isBig);
				printer.cleanSrceen();
				GetStrPic(printer, buffer, x, (y + 1) / 2);
				getchar();

				delete[] buffer;
			}
			break;
		case 2://大图
		case 3:
			{
				char* buffer = new char[((x + 1) / 2) * ((y + 3) / 4)];
				for (size_t i = 0; i + 3 < y; i += 4)
				{
					for (size_t j = 0; j + 1 < x; j += 2)
					{
						int sum = 0;
						for (int k = 0; k < 8; k++)
							sum += (int)(picGray[(int)i + k % 4][(int)j + k / 4]);
						buffer[cnt++] = Gray2Str(sum >> 3);
					}
				}
				FastPrinter printer((x + 1) / 2, (y + 3) / 4, charSize + isBig);
				printer.cleanSrceen();
				GetStrPic(printer, buffer, (x + 1) / 2, (y + 3) / 4);
				getchar();
				delete[] buffer;
			}
			break;
		default://超大图
			{
				char* buffer = new char[((x + 3) / 4) * ((y + 7) / 8)];
				for (size_t i = 0; i + 7 < y; i += 8)
				{
					for (size_t j = 0; j + 3 < x; j += 4)
					{
						int sum = 0;
						for (int k = 0; k < 32; k++)
							sum += (int)(picGray[(int)i + k % 8][(int)j + k / 8]);
						buffer[cnt++] = Gray2Str(sum >> 5);
					}
				}
				FastPrinter printer((x + 3) / 4, (y + 7) / 8, charSize + isBig);
				printer.cleanSrceen();
				GetStrPic(printer, buffer, (x + 3) / 4, (y + 7) / 8);
				getchar();

				delete[] buffer;

			}
	}

	delete[] picGray.data;
	delete[] picRGB.data;
}

//设置控制台大小
static void SetConsoleSize(int width, int height) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SMALL_RECT r = { 0, 0, (short)(width - 1),short(height - 1) };
	SetConsoleWindowInfo(hConsole, TRUE, &r);
	COORD bufferSize = { (short)width, (short)height };
	SetConsoleScreenBufferSize(hConsole, bufferSize);
}

//设置控制台字体大小
static void SetConsoleFontSize(int fontSize) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_FONT_INFOEX fontInfo;
	fontInfo.cbSize = sizeof(CONSOLE_FONT_INFOEX);
	GetCurrentConsoleFontEx(hConsole, FALSE, &fontInfo);
	fontInfo.dwFontSize.Y = fontSize;
	SetCurrentConsoleFontEx(hConsole, FALSE, &fontInfo);
}

//初始化控制台
static void initConsole()
{
	SetConsoleSize(80, 40);
	SetConsoleFontSize(16);
}

//展示图片菜单
void ShowPicMenu(int& choice, char& ifBig)
{
	initConsole();
	printf("*************************************************************\n");
	printf("*********************请选择要展示的图片:*********************\n");
	printf("**1. airplane      *       2.baboon          *    3.barbara**\n");
	printf("**4. cameraman             5.compa                6.goldhill*\n");
	printf("**7. lena        *         8.lena(70*70)   *      9.milkdrop*\n");
	printf("**10.peppers        *     11.woman        0.退出图片展示程序*\n");
	printf("*************************************************************\n");
	printf("*************************************************************\n");
	printf("请输入您的选择:\n");

	cin >> choice;
	while (!cin.good() || choice > 11 || choice < 0)
	{
		cin.clear();
		cin.ignore(65536, '\n');
		cct_cls();
		printf("*************************************************************\n");
		printf("*********************请选择要展示的图片:*********************\n");
		printf("**1. airplane      *       2.baboon          *    3.barbara**\n");
		printf("**4. cameraman             5.compa                6.goldhill*\n");
		printf("**7. lena        *         8.lena(70*70)   *      9.milkdrop*\n");
		printf("**10.peppers        *     11.woman        0.退出图片展示程序*\n");
		printf("*************************************************************\n");
		printf("*************************************************************\n");
		printf("请重新输入您的选择:\n");
		cin >> choice;
	}

	if (choice == 0)
	{
		return;
	}
	cout << "是否放大图片(y/n):" << endl;
	cin >> ifBig;
	while (ifBig != 'y' && ifBig != 'n' && ifBig != 'Y' && ifBig != 'N')
	{
		cout << "请重新输入是否放大图片(y/n):" << endl;
		cin.ignore(65536, '\n');
		cin >> ifBig;
	}
	cout << "按回车键展示第" << choice << "号图片" << endl;
	getchar();
	getchar();
}

//从txt文件读取数据
void readFromTxtFiles() {
	// 定义目标目录
	const char* directory = TEMPTXT;

	for (int i = 0; i < ROWS; ++i) {
		// 构建文件名
		char fileName[100];
		snprintf(fileName, sizeof(fileName), "%s/" NEW_PREFIX "_%04d.txt", directory, i + 1);

		FILE* file = fopen(fileName, "rb");
		if (file == NULL) {
			perror("无法打开文件");
			continue;
		}

		// 读取数据
		size_t read = fread(videoChar[i], sizeof(char), COLS, file);
		if (read != COLS) {
			perror("读取文件失败");
		}

		fclose(file);
		printf("读取文件 %s 完成\n", fileName);
	}
}

//保存字符画数据到txt文件
void saveToTxtFiles() {
	// 定义目标目录
	const char* directory = TEMPTXT;

	for (int i = 0; i < ROWS; ++i) {
		// 构建文件名
		char fileName[100];
		snprintf(fileName, sizeof(fileName),"%s\\" NEW_PREFIX "_%04d.txt", directory, i + 1);

		FILE* file = fopen(fileName, "wb");
		if (file == NULL) {
			perror("无法打开文件");
			continue;
		}

		// 写入数据
		size_t written = fwrite(videoChar[i], sizeof(char), COLS, file);
		if (written != COLS) {
			perror("写入文件失败");
		}

		fclose(file);
		printf("写入文件 %s 完成\n", fileName);
	}
}

//播放音频
void playAudio(LPCWSTR audioFile) 
{
	PlaySound(audioFile, NULL, SND_FILENAME | SND_ASYNC);
}

// 计算帧延迟
int calculateFrameDelay(double fps) {
	return static_cast<int>(1000.0 / fps);
}


//展示视频
#ifdef PRE //若此时没有把图片先转成txt，先转换
void showVideo()
{
	// 创建一个线程来播放音频，注意传递参数的方式

	UINT pic_x, pic_y;
	PicReader reader;
	const char* firstPic = { VEDIOPATH "\\" NEW_PREFIX "_0001.jpg" };
	reader.readPic(firstPic);//先读第一张，初始化各种控制台数据

	Array picRGB;
	Array picGray;

	picRGB.issubmatrix = false;
	reader.getData(pic_x, pic_y, picRGB);
	RGB2Gray(picGray, picRGB, pic_x, pic_y);

	FastPrinter printer((pic_x + X_MAG-1)/X_MAG, (pic_y + Y_MAG-1)/Y_MAG, FONTSIZE);
	size_t temp_size = ((pic_x + X_MAG-1)/X_MAG) * ((pic_y + Y_MAG-1)/Y_MAG);
	BYTE* frontColorBuffer = new BYTE[(temp_size << 1) + temp_size];
	BYTE* backColorBuffer = new BYTE[(temp_size << 1) + temp_size];
	printer.cleanSrceen();//清屏
	initConsole();
	cout << "正在将视频转换为字符画，请耐心等待。。。" << endl;
	for (int i = 0; i < temp_size; i++)//设置背景色为白，前景色为黑
	{
		frontColorBuffer[i * 3] = 0;
		frontColorBuffer[i * 3 + 1] = 0;
		frontColorBuffer[i * 3 + 2] = 0;
		backColorBuffer[i * 3] = 255;
		backColorBuffer[i * 3 + 1] = 255;
		backColorBuffer[i * 3 + 2] = 255;
	}

	LARGE_INTEGER frequency;
	LARGE_INTEGER start, end;

	QueryPerformanceFrequency(&frequency);
	QueryPerformanceCounter(&start);
	char imageFileName[100];
	size_t cnt = 0;
	for (int k = 1; k <= ROWS; k++)
	{
		snprintf(imageFileName, sizeof(imageFileName), VEDIOPATH "\\" NEW_PREFIX "_%04d.jpg", k);
		reader.readPic(imageFileName);
		reader.getData(pic_x, pic_y, picRGB);
		RGB2Gray(picGray, picRGB, pic_x, pic_y);
		for (size_t i = 0; i + Y_MAG -1< pic_y; i +=Y_MAG )
		{
			for (size_t j = 0; j + X_MAG-1 < pic_x; j += X_MAG)
			{
				videoChar[k - 1][cnt++] = Gray2Str((int)(picGray[(int)i][(int)j]));
			}
		}
		//
	//	printer.draw(true);//绘制
		cnt = 0;
	}
	QueryPerformanceCounter(&end);
	printer.cleanSrceen();

	LPCWSTR audioFile = toWchar(VEDIOPATH "\\" NEW_PREFIX "_audio.wav");
	std::thread audioThread(playAudio, audioFile);
	for (int i = 0; i < ROWS; i++)
	{
		printer.setData(videoChar[i], frontColorBuffer, backColorBuffer);//设置数据
		printer.draw(true);
	}

	audioThread.join();
	initConsole();

	double decompressDuration = (double)(end.QuadPart - start.QuadPart) / frequency.QuadPart * 1000;
	cout << "转换时长: " << decompressDuration << " 毫秒。" << endl;
	saveToTxtFiles();


	delete[] frontColorBuffer;
	delete[] backColorBuffer;
	delete[] picGray.data;
	delete[] picRGB.data;
}
#else
void showVideo()
{
	PicReader reader;
	UINT pic_x, pic_y;
	const char* firstPic = { VEDIOPATH "\\" NEW_PREFIX "_0001.jpg" };
	reader.readPic(firstPic);
	Array picRGB;
	reader.getData(pic_x, pic_y, picRGB);
	initConsole();
	FastPrinter printer((pic_x + X_MAG-1) /X_MAG, (pic_y + Y_MAG-1)/Y_MAG, FONTSIZE);  //对于不同的图片，不同的分辨率，可以调整这个参数，这里X方向缩小4倍，Y方向缩小8倍
	size_t temp_size = ((pic_x + X_MAG-1)/ X_MAG) * ((pic_y + Y_MAG-1) /Y_MAG);  //对于不同的图片，不同的分辨率，可以调整这个参数
	BYTE* frontColorBuffer = new BYTE[(temp_size << 1) + temp_size];
	BYTE* backColorBuffer = new BYTE[(temp_size << 1) + temp_size];

	// 初始化颜色
	for (int i = 0; i < temp_size; i++) {
		frontColorBuffer[i * 3] = 0;
		frontColorBuffer[i * 3 + 1] = 0;
		frontColorBuffer[i * 3 + 2] = 0;
		backColorBuffer[i * 3] = 255;
		backColorBuffer[i * 3 + 1] = 255;
		backColorBuffer[i * 3 + 2] = 255;
	}

	readFromTxtFiles();
	LPCWSTR audioFile = toWchar(VEDIOPATH "\\" NEW_PREFIX "_audio.wav");
	
	std::thread audioThread(playAudio, audioFile);

	LARGE_INTEGER frequency;
	QueryPerformanceFrequency(&frequency);
	LARGE_INTEGER start, current;
	QueryPerformanceCounter(&start);

	double frameDuration = 1000.0 / frameRate;

	for (int i = 0; i < ROWS; )
	{
		QueryPerformanceCounter(&current);
		double elapsedTime = static_cast<double>(current.QuadPart - start.QuadPart) / frequency.QuadPart * 1000;
		double nextFrameTime = (i + 1) * frameDuration;

		// 渲染当前帧
		printer.setData(videoChar[i], frontColorBuffer, backColorBuffer);
		printer.draw(true);

		QueryPerformanceCounter(&current);
		double newElapsedTime = static_cast<double>(current.QuadPart - start.QuadPart) / frequency.QuadPart * 1000;

		if (newElapsedTime < nextFrameTime) {
			std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(nextFrameTime - newElapsedTime)));
			i++;
		}
		else
		{
			// 当前帧延迟过大，尝试跳帧
			while (newElapsedTime > nextFrameTime && i < ROWS) {
				i++;
				nextFrameTime = (i + 1) * frameDuration;
			}
		}
	}

	QueryPerformanceCounter(&current);
	printer.cleanSrceen();

	audioThread.join();
	initConsole();

	double totalDuration = static_cast<double>(current.QuadPart - start.QuadPart) / frequency.QuadPart * 1000;
	std::cout << "总时长: " << totalDuration << " 毫秒。" << std::endl;

	delete[] frontColorBuffer;
	delete[] backColorBuffer;
	delete[] picRGB.data;
}

#endif //  PRE

//主菜单
char Menu()
{
	initConsole();
	printf("*************************************************************\n");
	printf("*                       1.图片展示                          *\n");
	printf("*               2.视频展示(播放前请调节音量)                *\n");
	printf("*                       0.退出程序                          *\n");
	printf("*************************************************************\n");
	printf("请输入您的选择:\n");
	int c;
	c = _getch();
	while (c != '1' && c != '2' && c != '0')
	{
		cct_cls();
		printf("*************************************************************\n");
		printf("*                       1.图片展示                          *\n");
		printf("*               2.视频展示(播放前请调节音量)                *\n");
		printf("*                       0.退出程序                          *\n");
		printf("*************************************************************\n");
		printf("请重新输入您的选择:\n");

		c = _getch();
	}
	cct_cls();
	return c;
}

int main()
{
	const char* photoName[] = { "classic_picture\\airplane.jpg","classic_picture\\baboon.jpg",
									"classic_picture\\barbara.jpg","classic_picture\\cameraman.jpg",
									"classic_picture\\compa.png","classic_picture\\goldhill.jpg",
									"classic_picture\\lena.jpg","classic_picture\\lena1.jpg",
									"classic_picture\\milkdrop.jpg","classic_picture\\peppers.jpg","classic_picture\\woman.jpg" };

	while (1)
	{
		char choice = Menu();
		switch (choice)
		{
			case '1':
				{
					initConsole();
					char c;
					int index;
					while (1)
					{
						ShowPicMenu(index, c);
						if (index)
							showStrPic(photoName[index - 1], c == 'y' || c == 'Y');
						else
							break;
					}
				}
				cct_cls();
				break;
			case '2':
				initConsole();
				cout << "按任意键开始播放视频" << endl;
				getchar();
				showVideo();
				initConsole();
				cct_cls();
				cout << "视频播放完毕，按任意键继续" << endl;
				getchar();
				cct_cls();
				break;
			case '0':
				initConsole();
				return 0;
				break;
		}
	}
	return 0;
}
