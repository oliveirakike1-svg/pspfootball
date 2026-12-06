
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <stdio.h>

PSP_MODULE_INFO("PSP FOOTBALL 27", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

int menu = 0;
int minuto = 0;
int golsCasa = 0;
int golsFora = 0;

int sair = 0;

void partida(void)
{
    minuto = 0;
    golsCasa = 0;
    golsFora = 0;

    while (1)
    {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1);

        pspDebugScreenClear();
        pspDebugScreenSetXY(10, 3);
        pspDebugScreenPrintf("PSP FOOTBALL 27");

        pspDebugScreenSetXY(8, 8);
        pspDebugScreenPrintf("GREMIO  %d x %d  ADVERSARIO",
                             golsCasa, golsFora);

        pspDebugScreenSetXY(10, 12);
        pspDebugScreenPrintf("MINUTO: %d", minuto);

        pspDebugScreenSetXY(5, 20);
        pspDebugScreenPrintf("X: Avancar minuto");
        pspDebugScreenSetXY(5, 21);
        pspDebugScreenPrintf("O: Voltar ao menu");

        if (pad.Buttons & PSP_CTRL_CROSS)
        {
            minuto++;
            if (minuto >= 90)
                minuto = 90;
            sceKernelDelayThread(200000);
        }

        if (pad.Buttons & PSP_CTRL_CIRCLE)
        {
            sceKernelDelayThread(200000);
            return;
        }

        if (minuto >= 90)
        {
            pspDebugScreenSetXY(10, 16);
            pspDebugScreenPrintf("FIM DE JOGO!");
        }

        sceDisplayWaitVblankStart();
    }
}

int main(void)
{
    pspDebugScreenInit();

    while (!sair)
    {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1);

        pspDebugScreenClear();
        pspDebugScreenSetXY(10, 3);
        pspDebugScreenPrintf("PSP FOOTBALL 27");

        pspDebugScreenSetXY(10, 7);
        pspDebugScreenPrintf("%s Jogar partida",
                             menu == 0 ? ">" : " ");

        pspDebugScreenSetXY(10, 9);
        pspDebugScreenPrintf("%s Sobre o jogo",
                             menu == 1 ? ">" : " ");

        pspDebugScreenSetXY(10, 11);
        pspDebugScreenPrintf("%s Sair",
                             menu == 2 ? ">" : " ");

        pspDebugScreenSetXY(5, 20);
        pspDebugScreenPrintf("Direcional: navegar");
        pspDebugScreenSetXY(5, 21);
        pspDebugScreenPrintf("X: selecionar");

        if (pad.Buttons & PSP_CTRL_UP)
        {
            menu--;
            if (menu < 0) menu = 2;
            sceKernelDelayThread(180000);
        }

        if (pad.Buttons & PSP_CTRL_DOWN)
        {
            menu++;
            if (menu > 2) menu = 0;
            sceKernelDelayThread(180000);
        }

        if (pad.Buttons & PSP_CTRL_CROSS)
        {
            sceKernelDelayThread(200000);

            if (menu == 0)
                partida();

            if (menu == 1)
            {
                pspDebugScreenClear();
                pspDebugScreenPrintf(
                    "PSP FOOTBALL 27\n"
                    "Prototipo de futebol para PSP.\n"
                    "Desenvolvido em C.\n\n"
                    "Pressione O para voltar."
                );

                while (1)
                {
                    sceCtrlReadBufferPositive(&pad, 1);
                    if (pad.Buttons & PSP_CTRL_CIRCLE)
                        break;
                    sceDisplayWaitVblankStart();
                }
            }

            if (menu == 2)
                sair = 1;
        }

        sceDisplayWaitVblankStart();
    }

    sceKernelExitGame();
    return 0;
}
