#include<Windows.h>
#include<iostream>
BOOL my_writefile()
{
    //4.创建文件
    HANDLE hFile = CreateFile(L"E:\\zuoye\\进程线程\\文件操作\\123.txt", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    //5.写文件
    DWORD dwBytesWritten;
    WriteFile(hFile, "Hello World!", 13, &dwBytesWritten, NULL);
    CloseHandle(hFile);
    return TRUE;
}
int main()
{
    //1.Delete the file
    //DeleteFile(L"C:\\Users\\xing\\Pictures\\1.bmp");
    //2.Copy a file
    //CopyFile(L"C:\\Users\\xing\\Pictures\\Screenshots\\1.bmp",L"C:\\Users\\xing\\Pictures\\1.png",FALSE);
    //3.移动文件
    /*if (MoveFile(L"C:\\Users\\xing\\Pictures\\1.bmp", L"C:\\Users\\xing\\Pictures\\Screenshots\\1.bmp")
        )
    {
        printf("Move file successfully!\n");
    }
    else
    {
        printf("Move file failed!Error code:%d\n", GetLastError());
    }*/
    //6.遍历文件
    WIN32_FIND_DATA findData;
    HANDLE hfile=FindFirstFile(L"C:\\Users\\xing\\Pictures\\*", &findData);
    
    FILETIME localTime{0};
    SYSTEMTIME systemTime{0};
    FileTimeToLocalFileTime(&findData.ftCreationTime, &localTime);
    FileTimeToSystemTime(&localTime, &systemTime);
    if (hfile != INVALID_HANDLE_VALUE)
    {
        do
        {
            printf("%ls", findData.cFileName);
            if(findData.dwFileAttributes& FILE_ATTRIBUTE_DIRECTORY)
            {
                printf("是否隐藏：是\n");
            }
            else
            {
                printf("是否隐藏：否\n");
            }
           
        } while (FindNextFile(hfile, &findData));
    }
        
    return 0;
}