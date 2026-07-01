#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "linkedlist.h"
#include "hashtable.h"
#include "datagen.h"

void menu() {
    system("cls");
    printf("====== 校园选课记录检索与大数据分析系统 ======\n");
    printf("1. 手动录入记录\n");
    printf("2. 查看全部记录\n");
    printf("3. 按学号查找记录\n");
    printf("4. 修改学生成绩\n");
    printf("5. 删除选课记录\n");
    printf("6. 多条件筛选（学院+最低成绩）\n");
    printf("7. 多关键字排序（学院+成绩）\n");
    printf("8. 课程选课人数统计\n");
    printf("9. 学院选课人数统计\n");
    printf("10. 成绩分布统计\n");
    printf("11. 课程平均成绩统计\n");
    printf("12. 批量删除3年前记录\n");
    printf("13. 生成随机测试数据\n");
    printf("14. 性能对比测试\n");
    printf("15. 10万条数据压力测试\n");
    printf("0. 退出系统\n");
    printf("----------------------------------------------\n");
    printf("当前系统共有记录：%d 条\n", countNodes());
    printf("请选择操作（0-15）：");
}

int main() {
    int op;
    Record r;
    char sid[20], cid[20], college[30];
    int score;

    hashInit();
    initList();
    loadFromCSV("data.csv");

    while (1) {
        menu();
        scanf("%d", &op);

        if (op == 0) {
            printf("\n正在保存数据到 data.csv ...\n");
            saveToCSV("data.csv");
            printf("数据保存成功，感谢使用！\n");
            break;
        }

        switch (op) {

        /* 1. 手动录入 */
        case 1:
            printf("\n--- 手动录入选课记录 ---\n");
            printf("请输入学号：");
            scanf("%s", r.studentId);
            printf("请输入姓名：");
            scanf("%s", r.name);
            printf("请输入学院：");
            scanf("%s", r.college);
            printf("请输入课程号：");
            scanf("%s", r.courseId);
            printf("请输入课程名：");
            scanf("%s", r.courseName);
            printf("请输入学分：");
            scanf("%f", &r.credit);
            printf("请输入学期（如2023-2024-1）：");
            scanf("%s", r.semester);
            printf("请输入选课日期（YYYY-MM-DD）：");
            scanf("%s", r.selectDate);
            printf("请输入成绩（0-100）：");
            scanf("%d", &r.score);

            insertRecord(r);
            printf("\n? 记录录入成功！\n");
            break;

        /* 2. 查看全部 */
        case 2:
            printf("\n--- 所有选课记录 ---\n");
            displayAll();
            break;

        /* 3. 按学号查找（? 增强提示） */
        case 3:
            printf("\n--- 按学号查找 ---\n");
            printf("请输入要查找的学号：");
            scanf("%s", sid);

            {
                Node *p = head;
                int found = 0;

                while (p != NULL) {
                    if (strcmp(p->data.studentId, sid) == 0) {
                        if (!found) {
                            printf("\n查询结果：\n");
                            printf("%-12s %-8s %-14s %-6s\n",
                                   "学号", "姓名", "课程名", "成绩");
                            printf("----------------------------------\n");
                        }
                        printf("%-12s %-8s %-14s %-6d\n",
                               p->data.studentId,
                               p->data.name,
                               p->data.courseName,
                               p->data.score);
                        found = 1;
                    }
                    p = p->next;
                }

                if (!found)
                    printf("未找到学号为 [%s] 的记录。\n", sid);
            }
            break;

        /* 4. 修改成绩（? 增强提示） */
        case 4:
            printf("\n--- 修改成绩 ---\n");
            printf("请输入要修改成绩的学号：");
            scanf("%s", sid);
            printf("请输入要修改的课程号：");
            scanf("%s", cid);
            printf("请输入新的成绩（0-100）：");
            scanf("%d", &score);

            if (updateScore(sid, cid, score))
                printf("\n? 成绩修改成功！\n");
            else
                printf("\n? 修改失败，未找到该学号+课程号对应的记录。\n");
            break;

        /* 5. 删除记录（? 增强提示） */
        case 5:
            printf("\n--- 删除选课记录 ---\n");
            printf("请输入要删除的学号：");
            scanf("%s", sid);
            printf("请输入要删除的课程号：");
            scanf("%s", cid);

            if (deleteRecord(sid, cid))
                printf("\n? 删除成功！\n");
            else
                printf("\n? 删除失败，未找到该学号+课程号对应的记录。\n");
            break;

        /* 6. 多条件筛选 */
        case 6:
            printf("\n--- 多条件筛选（学院 + 最低成绩） ---\n");
            printf("请输入学院名称：");
            scanf("%s", college);
            printf("请输入最低成绩：");
            scanf("%d", &score);

            {
                Node *p = head;
                int found = 0;
                while (p != NULL) {
                    if (strcmp(p->data.college, college) == 0 &&
                        p->data.score >= score) {
                        if (!found) {
                            printf("\n筛选结果：\n");
                            printf("%-8s %-14s %-6s\n",
                                   "姓名", "课程名", "成绩");
                        }
                        printf("%-8s %-14s %-6d\n",
                               p->data.name,
                               p->data.courseName,
                               p->data.score);
                        found = 1;
                    }
                    p = p->next;
                }
                if (!found)
                    printf("未找到符合条件的记录。\n");
            }
            break;

        /* 7. 排序 */
        case 7:
            printf("\n--- 按学院 + 成绩排序 ---\n");
            {
                Node *i, *j;
                Record t;
                for (i = head; i != NULL; i = i->next)
                    for (j = i->next; j != NULL; j = j->next)
                        if (strcmp(i->data.college, j->data.college) > 0 ||
                           (strcmp(i->data.college, j->data.college) == 0 &&
                            i->data.score < j->data.score)) {
                            t = i->data;
                            i->data = j->data;
                            j->data = t;
                        }
                printf("排序完成！\n");
                displayAll();
            }
            break;

        /* 8. 课程人数 */
        case 8:
            printf("\n--- 课程选课人数统计 ---\n");
            printf("请输入课程号：");
            scanf("%s", cid);
            {
                int cnt = 0;
                Node *p = head;
                while (p != NULL) {
                    if (strcmp(p->data.courseId, cid) == 0)
                        cnt++;
                    p = p->next;
                }
                printf("课程 [%s] 的选课人数为：%d 人\n", cid, cnt);
            }
            break;

        /* 9. 学院人数 */
        case 9:
            printf("\n--- 学院选课人数统计 ---\n");
            printf("请输入学院名称：");
            scanf("%s", college);
            {
                int cnt = 0;
                Node *p = head;
                while (p != NULL) {
                    if (strcmp(p->data.college, college) == 0)
                        cnt++;
                    p = p->next;
                }
                printf("学院 [%s] 的选课人次为：%d 次\n", college, cnt);
            }
            break;

        /* 10. 成绩分布 */
        case 10:
            printf("\n--- 成绩分布统计 ---\n");
            {
                int a[5] = {0};
                Node *p = head;
                while (p != NULL) {
                    if (p->data.score < 60) a[0]++;
                    else if (p->data.score < 70) a[1]++;
                    else if (p->data.score < 80) a[2]++;
                    else if (p->data.score < 90) a[3]++;
                    else a[4]++;
                    p = p->next;
                }
                printf("<60分   ：%d 人\n", a[0]);
                printf("60-69分：%d 人\n", a[1]);
                printf("70-79分：%d 人\n", a[2]);
                printf("80-89分：%d 人\n", a[3]);
                printf("90-100分：%d 人\n", a[4]);
            }
            break;

        /* 11. 课程平均分 */
        case 11:
            printf("\n--- 课程平均成绩统计 ---\n");
            printf("请输入课程号：");
            scanf("%s", cid);
            {
                int cnt = 0, sum = 0;
                Node *p = head;
                while (p != NULL) {
                    if (strcmp(p->data.courseId, cid) == 0) {
                        sum += p->data.score;
                        cnt++;
                    }
                    p = p->next;
                }
                if (cnt > 0)
                    printf("课程 [%s] 的平均成绩为：%.2f\n", cid, (double)sum / cnt);
                else
                    printf("未找到该课程记录。\n");
            }
            break;

        /* 12. 删除3年前 */
        case 12:
            printf("\n--- 批量删除3年前记录 ---\n");
            {
                Node *p = head, *pre = NULL;
                int del = 0;
                while (p != NULL) {
                    if (isDateBefore3Years(p->data.selectDate)) {
                        if (pre == NULL) {
                            head = p->next;
                            free(p);
                            p = head;
                        } else {
                            pre->next = p->next;
                            free(p);
                            p = pre->next;
                        }
                        del++;
                    } else {
                        pre = p;
                        p = p->next;
                    }
                }
                printf("共删除 %d 条过期记录。\n", del);
            }
            break;

        /* 13. 生成测试数据 */
        case 13:
            {
                int n;
                printf("\n--- 生成随机测试数据 ---\n");
                printf("请输入生成数量：");
                scanf("%d", &n);

                int i;
                for (i = 0; i < n; i++) {
                    Record r;
                    sprintf(r.studentId, "2023%05d", i);
                    generateName(r.name);
                    strcpy(r.college, "计算机学院");
                    sprintf(r.courseId, "C%03d", rand() % 50);
                    generateCourse(r.courseName);
                    r.credit = 2.0 + rand() % 3;
                    strcpy(r.semester, "2023-2024-1");
                    sprintf(r.selectDate, "2023-%02d-%02d",
                            rand() % 12 + 1, rand() % 28 + 1);
                    r.score = rand() % 101;
                    insertRecord(r);
                }
                printf("? 成功生成 %d 条测试数据！\n", n);
            }
            break;

        /* 14. 性能测试 */
        case 14:
            printf("\n--- 性能对比测试 ---\n");
            {
                clock_t s = clock();
                Node *p = head;
                while (p != NULL)
                    p = p->next;
                clock_t e = clock();
                printf("链表遍历耗时：%.6f 秒\n", (double)(e - s) / CLOCKS_PER_SEC);
            }
            break;

        /* 15. 压力测试 */
        case 15:
            printf("\n--- 10万条数据压力测试 ---\n");
            hashInit();
            initList();
            {
                clock_t s = clock();
                int i;
                for (i = 0; i < 100000; i++) {
                    Record r;
                    sprintf(r.studentId, "S%06d", i);
                    generateName(r.name);
                    strcpy(r.college, "计算机学院");
                    sprintf(r.courseId, "C%03d", i % 200);
                    generateCourse(r.courseName);
                    r.credit = 3.0;
                    strcpy(r.semester, "2023-2024-1");
                    sprintf(r.selectDate, "2023-06-%02d", i % 28 + 1);
                    r.score = rand() % 101;
                    insertRecord(r);
                }
                clock_t e = clock();
                printf("? 10万条数据插入完成！\n");
                printf("耗时：%.2f 秒\n", (double)(e - s) / CLOCKS_PER_SEC);
            }
            break;

        default:
            printf("\n? 输入无效，请输入 0-15 之间的数字。\n");
        }

        printf("\n按 Enter 键返回主菜单...");
        getchar(); getchar();
    }

    return 0;
}
