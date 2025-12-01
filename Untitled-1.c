#include <stdio.h>
#include <string.h>
#include <ctype.h>
typedef struct
{
    char empId[20];
    char position[15];
    char name[50];
    double baseSalary;
    int workDay;
} Employee;
typedef struct
{
    int LogId;
    char empId[20];
    char date[20];
    char status[10];
} TimeSheet;
int isValidName(const char *s)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (!(isalpha((unsigned char)s[i]) || isdigit((unsigned char)s[i]) || isspace((unsigned char)s[i])))
        {
            return 0; // nếu có ký tự không hợp lệ
        }
    }
    return 1; // hợp lệ
}

void trim(char *str)
{
    int end = strlen(str) - 1;
    while (end >= 0 && str[end] == ' ')
    {
        str[end] = '\0';
        end--;
    }
    int start = 0;
    while (str[start] == ' ')
    {
        start++;
    }
    if (start > 0)
        memmove(str, str + start, strlen(str + start) + 1);
}
int isValidString(const char *str, int allowDigit)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        char c = str[i];

        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
            continue;

        if (allowDigit && (c >= '0' && c <= '9'))
            continue;

        if (c == ' ')
            continue;

        return 0; // ký tự không hợp lệ
    }
    return 1;
}

void clearBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

float getFloatInput(const char *prompt)
{
    char input[100];
    float value;
    int success;
    do
    {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        // Ktra rong
        if (strlen(input) == 0)
        {
            printf("Khong duoc de trong!\n");
            continue;
        }
        // check xem co hop le khong
        success = sscanf(input, "%f", &value);

        if (success != 1 || value < 0)
        {
            printf("Nhap sai! Vui long nhap so thuc >= 0.\n");
            success = 0;
        }

    } while (success != 1);

    return value;
}
int isOnlySpaces(const char *s)
{
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (!isspace((unsigned char)s[i]))
        {
            return 0; // có ký tự khác space
        }
    }
    return 1; // khoang tram
}
// ham input
int isAllDigits(const char *s)
{
    if (strlen(s) == 0)
        return 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (!isdigit((unsigned char)s[i]))
        {
            return 0; // gap ki tu khong phai so
        }
    }
    return 1; // hợp lệ
}

int getIntInput(const char *prompt)
{
    char input[100];
    int value;
    int success;

    do
    {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);

        // xóa newline
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0)
        {
            printf("Khong duoc de trong!\n");
            continue;
        }

        // kiểm tra toàn số
        if (!isAllDigits(input))
        {
            printf("Nhap sai! Chi duoc nhap so  >= 0.\n");
            success = 0;
            continue;
        }

        success = sscanf(input, "%d", &value);

        if (success != 1 || value < 0)
        {
            printf("Nhap sai! Vui long nhap so  >= 0.\n");
            success = 0;
        }
    } while (success != 1);

    return value;
}

void inputString(char *str, int size, char msg[])
{
    do
    {
        printf("%s", msg);
        fgets(str, size, stdin);
        str[strcspn(str, "\n")] = 0; // xóa newline

        if (strlen(str) == 0 || isOnlySpaces(str))
        {
            printf("Khong duoc de trong hoac chi co space!\n");
        }
        else if (!isValidName(str))
        {
            printf("Khong duoc nhap ky tu dac biet! Chi duoc nhap chu cai, so va space.\n");
            str[0] = '\0';
        }
    } while (strlen(str) == 0 || isOnlySpaces(str) || !isValidName(str));
}

// F01
void AddEmployee(Employee *empList, int *empCount)
{
    if (*empCount >= 30)
    {
        printf("Danh sach nhan vien da day, khong the them moi!\n");
        return;
    }

    int i = *empCount;
    char tempId[20];
    int isDuplicate;

    do
    {
        isDuplicate = 0;
        inputString(tempId, sizeof(tempId), "Nhap Employee ID: ");
        for (int k = 0; k < *empCount; k++)
        {
            if (strcmp(empList[k].empId, tempId) == 0)
            {
                printf("Loi: Ma nhan vien da ton tai! Vui long nhap lai.\n");
                isDuplicate = 1;
                break;
            }
        }
    } while (isDuplicate == 1);

    strcpy(empList[i].empId, tempId);

    // inputString(empList[i].name, sizeof(empList[i].name), "Nhap ho va ten: ");
    inputString(empList[i].position, sizeof(empList[i].position), "Nhap chuc vu: ");

    empList[i].baseSalary = getFloatInput("Nhap luong co ban: ");
    empList[i].workDay = 0;

    (*empCount)++;
    printf("Them nhan vien thanh cong!\n");
}
// F02
void UpdateEmployee(Employee *empList, int empCount)
{
    char id[20];
    inputString(id, sizeof(id), "Nhap Employee ID can cap nhat: ");

    for (int i = 0; i < empCount; i++)
    {
        if (strcmp(empList[i].empId, id) == 0)
        {
            inputString(empList[i].name, sizeof(empList[i].name), "Nhap ten moi: ");
            inputString(empList[i].position, sizeof(empList[i].position), "Nhap chuc vu moi: ");

            empList[i].baseSalary = getFloatInput("Nhap luong co ban moi: ");
            empList[i].workDay = 0;

            printf("Cap nhat thanh cong!\n");
            return;
        }
    }
    printf("Khong tim thay Employee ID!\n");
}
// F03
void DeleteEmployee(Employee *empList, int *empCount)
{
    if (*empCount == 0)
    {
        printf("Danh sach nhan vien rong!\n");
        return;
    }

    char id[20];
    inputString(id, sizeof(id), "Nhap Employee ID can sa thai: ");

    for (int i = 0; i < *empCount; i++)
    {
        if (strcmp(empList[i].empId, id) == 0)
        {
            printf("Ban co chac chan muon sa thai nhan vien %s (ID: %s)? (1=Co, 0=Khong): ",
                   empList[i].name, empList[i].empId);
            int confirm = getIntInput("");

            if (confirm == 1)
            {
                // day phan tu phia sau len truoc
                for (int j = i; j < *empCount - 1; j++)
                {
                    empList[j] = empList[j + 1];
                }

                (*empCount)--;

                printf("Da sa thai nhan vien thanh cong!\n");
            }
            else
            {
                printf("Huy thao tac sa thai.\n");
            }
            return;
        }
    }

    printf("Khong tim thay Employee ID!\n");
}
// F04
void ShowEmployeeList(Employee *empList, int empCount)
{
    if (empCount == 0)
    {
        printf("\n--> Danh sach nhan vien rong!\n");
        return;
    }

    int pageSize = 3;
    int totalPages = (empCount + pageSize - 1) / pageSize;
    int currentPage = 1;

    while (1)
    {
        int start = (currentPage - 1) * pageSize;
        int end = start + pageSize;
        if (end > empCount)
            end = empCount;

        printf("\n__________________________________Danh Sach Nhan Vien_________________________________\n");
        printf("Trang %d/%d (Hien thi %d-%d tren tong %d nhan vien)\n",
               currentPage, totalPages, start + 1, end, empCount);
        printf("________________________________________________________________________________________\n");
        printf("%-15s | %-25s | %-12s | %-12s | %s\n",
               "Employee ID", "Name", "Position", "Salary", "Work Days");
        printf("________________________________________________________________________________________\n");

        for (int i = start; i < end; i++)
        {
            printf("%-15s | %-25s | %-12s | %12.2f | %9d\n",
                   empList[i].empId,
                   empList[i].name,
                   empList[i].position,
                   empList[i].baseSalary,
                   empList[i].workDay);
        }

        printf("________________________________________________________________________________________\n\n");

        if (currentPage > 1)
            printf("[1] trang truoc  ");
        if (currentPage < totalPages)
            printf("[2] trang sau  ");
        printf("[0] tro ve\n");
        printf("lua chon cua ban: ");
        char choice;
        scanf(" %c", &choice);
        if (choice == '0')
        {
            break;
        }
        else if ((choice == '2') && currentPage < totalPages)
        {
            currentPage++;
        }
        else if ((choice == '1') && currentPage > 1)
        {
            currentPage--;
        }
        else
        {
            printf("\n--> Lua chon khong hop le!\n");
            clearBuffer();
        }
    }
}
// F05
void SearchEmployeeByName(Employee *empList, int empCount)
{
    if (empCount == 0)
    {
        printf("Danh sach nhan vien rong!\n");
        return;
    }
    char searchName[50];
    inputString(searchName, sizeof(searchName), "Nhap ten nhan vien can tim: ");
    int found = 0;
    printf("________________________________________THONG TIN NHAN VIEN_______________________________________\n");
    printf("__________________________________________________________________________________________________\n");
    printf("%-10s | %-25s | %-20s | %-18s | %s\n",
           "Employee ID", "Name", "Position", "Salary", "Work Days");
    printf("__________________________________________________________________________________________________\n");
    for (int i = 0; i < empCount; i++)
    {
        // strstr tra ve con tro khi ten xuat hien trong employee.name
        if (strstr(empList[i].name, searchName) != NULL)
        {
            printf("%-11s |%-26s | %-20s | %-18.2f | %-12d \n",
                   empList[i].empId, empList[i].name, empList[i].position, empList[i].baseSalary, empList[i].workDay);
            found = 1;
        }
    }
    printf("__________________________________________________________________________________________________\n\n");
    if (!found)
    {
        printf("Khong tim thay nhan vien!\n");
    }
}
// F06
void SortEmployeeByBaseSalary(Employee *empList, int empCount)
{
    if (empCount == 0)
    {
        printf("Danh sach nhan vien rong!\n");
        return;
    }

    int type;
    printf("Chon kieu sap xep:\n");
    printf("1. Tang dan\n");
    printf("2. Giam dan\n");
    do
    {
        type = getIntInput("Nhap lua chon: ");
        if (type < 1 || type > 2)
        {
            printf("Lua chon khong hop le, vui long nhap lai!\n");
        }
        else
        {
            break;
        }
    } while (1);

    switch (type)
    {
    case 1:
        for (int i = 0; i < empCount - 1; i++)
        {
            int minIndex = i;
            for (int j = i + 1; j < empCount; j++)
            {
                if (empList[j].baseSalary < empList[minIndex].baseSalary)
                {
                    minIndex = j;
                }
            }
            Employee temp = empList[minIndex];
            empList[minIndex] = empList[i];
            empList[i] = temp;
        }
        break;
    case 2:
        for (int i = 0; i < empCount - 1; i++)
        {
            for (int j = 0; j < empCount - i - 1; j++)
            {
                if (empList[j].baseSalary < empList[j + 1].baseSalary)
                {
                    Employee temp = empList[j];
                    empList[j] = empList[j + 1];
                    empList[j + 1] = temp;
                }
            }
        }
        break;
    }
    printf("Sap xep thanh cong!\n");
}

void ShowmainMenu()
{
    printf("___________________________MENU CHINH_________________________\n");
    printf("|1. Quan li nhan vien                                        |\n");
    printf("|2. Nhan Vien Cham cong                                      |\n");
    printf("|3. Thoat chuong trinh                                       |\n");
    printf("|____________________________________________________________|\n");
}

void ManaMenu()
{
    printf("____________________ MENU QUAN LY NHAN VIEN ___________________\n");
    printf("|1. Them nhan vien                                            |\n");
    printf("|2. Cap nhat thong tin nhan vien                              |\n");
    printf("|3. Quan li nhan su                                           |\n");
    printf("|4. Hien thi danh sach nhan vien                              |\n");
    printf("|5. Tim kiem nhan vien                                        |\n");
    printf("|6. Sap xep danh sach theo luong (tang dan | giam dan)        |\n");
    printf("|7. Xem bang cong                                             |\n");
    printf("|8. Quay lai main menu                                        |\n");
    printf("|_____________________________________________________________|\n");
}

void employeeMenu()
{
    printf("_____________________EMPLOYEE MENU______________________\n");
    printf("|1. Cham cong                                           |\n");
    printf("|2. Quay lai main menu                                  |\n");
    printf("|_______________________________________________________|\n");
}

int main()
{
    TimeSheet tsList[100];
    Employee empList[30];
    int choice;
    int empCount = 9;
    int tsCount = 0;

    strcpy(empList[0].empId, "1");
    strcpy(empList[0].name, "Nghiem rang to");
    strcpy(empList[0].position, "rapper");
    empList[0].baseSalary = 1500;
    empList[0].workDay = 22;

    strcpy(empList[1].empId, "2");
    strcpy(empList[1].name, "Nguyen Cong Huong");
    strcpy(empList[1].position, "giao vien");
    empList[1].baseSalary = 800;
    empList[1].workDay = 20;

    strcpy(empList[2].empId, "3");
    strcpy(empList[2].name, "Nguyen Mai Lisa");
    strcpy(empList[2].position, "sep tong");
    empList[2].baseSalary = 18900;
    empList[2].workDay = 21;

    strcpy(empList[3].empId, "4");
    strcpy(empList[3].name, "Nghiem dinh binh");
    strcpy(empList[3].position, "dan tot");
    empList[3].baseSalary = 500;
    empList[3].workDay = 23;

    strcpy(empList[4].empId, "5");
    strcpy(empList[4].name, "Bui quang huy");
    strcpy(empList[4].position, "lao cong");
    empList[4].baseSalary = 450;
    empList[4].workDay = 22;

    strcpy(empList[5].empId, "6");
    strcpy(empList[5].name, "Bui nhat minh");
    strcpy(empList[5].position, "nhan vien");
    empList[5].baseSalary = 450;
    empList[5].workDay = 20;

    strcpy(empList[6].empId, "7");
    strcpy(empList[6].name, "Ngo dinh bao");
    strcpy(empList[6].position, "le tan");
    empList[6].baseSalary = 450;
    empList[6].workDay = 25;

    strcpy(empList[7].empId, "8");
    strcpy(empList[7].name, "tuan anh");
    strcpy(empList[7].position, "truong phong");
    empList[7].baseSalary = 700;
    empList[7].workDay = 23;

    strcpy(empList[8].empId, "9");
    strcpy(empList[8].name, "Ngo kha banh");
    strcpy(empList[8].position, "di tu");
    empList[8].baseSalary = 550;
    empList[8].workDay = 24;
    do
    {
        ShowmainMenu();
        choice = getIntInput("Nhap lua chon cua ban: ");

        switch (choice)
        {
        case 1:
        {
            int manaChoice;
            ManaMenu();
            manaChoice = getIntInput("Nhap lua chon cua ban: ");
            switch (manaChoice)
            {
            case 1:
                AddEmployee(empList, &empCount);
                break;
            case 2:
                UpdateEmployee(empList, empCount);
                break;
            case 3:
                DeleteEmployee(empList, &empCount);
                break;
            case 4:
                ShowEmployeeList(empList, empCount);
                break;
            case 5:
                SearchEmployeeByName(empList, empCount);
                break;
            case 6:
                SortEmployeeByBaseSalary(empList, empCount);
                break;
            case 7:
                break;
            case 8:
                ShowmainMenu();
                break;
            default:
                printf("Lua chon khong hop le!\n");
            }
            break;
        }
        case 2:
        {
            int empChoice;
            employeeMenu();
            empChoice = getIntInput("Nhap lua chon cua ban: ");
            switch (empChoice)
            {
            case 1:
                break;
            case 2:
                break;
            default:
                printf("Lua chon khong hop le!\n");
            }
            break;
        }
        case 3:
            printf("Cam On Da Su Dung Chuong Trinh\n");
            break;
        default:
            printf("Lua chon khong hop le!\n");
        }
    } while (choice != 3);
    return 0;
}
