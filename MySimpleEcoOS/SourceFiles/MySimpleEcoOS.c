/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   MySimpleEcoOS
 * </сводка>
 *
 * <описание>
 *   Точка входа для расширенного тестирования CEcoMemoryManager1Lab
 * </описание>
 */

#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoMemoryManager1Lab.h"
#include "IEcoInterfaceBus1.h"
#include "IdEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoIPCCMailbox1.h"
#include "IdEcoVFB1.h"
#include "IEcoVBIOS1Video.h"

extern char_t __heap_start__;

/*
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 * <описание>
 *   Точка входа
 * </описание>
 */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    IEcoMemoryManager1* pIMemMgr = 0;
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    IEcoVFB1* pIVFB = 0;
    ECO_VFB_1_SCREEN_MODE xScreenMode = { 0 };
    IEcoVBIOS1Video* pIVideo = 0;
    uint16_t y_pos = 0;

    result = GetIEcoComponentFactoryPtr_00000000000000000000000042757331->pVTbl->Alloc(
        GetIEcoComponentFactoryPtr_00000000000000000000000042757331, 0, 0, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0 && pIBus == 0) return result;

    pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31);
    pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1Lab, (IEcoUnknown*)GetIEcoComponentFactoryPtr_81589BFED0B84B1194524BEE623E1838);
    pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoIPCCMailbox1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302);
    pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoVFB1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188);

    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pIMemExt);
    if (result == 0 && pIMemExt != 0) {
        pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1Lab);
        pIMemExt->pVTbl->set_ExpandPool(pIMemExt, 1);
    }

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1Lab, 0, &IID_IEcoMemoryManager1, (void**)&pIMemMgr);
    if (result != 0 || pIMemMgr == 0) return -1;

    pIMemMgr->pVTbl->Init(pIMemMgr, &__heap_start__, 0x080000);

    pIMemMgr->pVTbl->QueryInterface(pIMemMgr, &IID_IEcoMemoryAllocator1, (void**)&pIMem);

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (void**)&pIVFB);
    if (result == 0 && pIVFB != 0) {
        pIVFB->pVTbl->get_Mode(pIVFB, &xScreenMode);
        pIVFB->pVTbl->Create(pIVFB, 0, 0, xScreenMode.Width, xScreenMode.Height);
        pIVFB->pVTbl->QueryInterface(pIVFB, &IID_IEcoVBIOS1Video, (void**)&pIVideo);
    }

    if (pIVideo == 0) return -1;

    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_CYAN, "BEST FIT TESTS", sizeof("BEST FIT TESTS") - 1);
    y_pos++;


    {
        pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "Test 1: Memory Block Coalescing", sizeof("Test 1: Memory Block Coalescing") - 1);

        voidptr_t part1 = pIMem->pVTbl->Alloc(pIMem, 100);
        voidptr_t part2 = pIMem->pVTbl->Alloc(pIMem, 100);
        voidptr_t part3 = pIMem->pVTbl->Alloc(pIMem, 100);

        if (!part1 || !part2 || !part3) {
            pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_RED, "Setup Error: Memory allocation failed", sizeof("Setup Error: Memory allocation failed") - 1);
        }
        else {
            pIMem->pVTbl->Free(pIMem, part1);
            pIMem->pVTbl->Free(pIMem, part3);
            pIMem->pVTbl->Free(pIMem, part2);

            voidptr_t merged_block = pIMem->pVTbl->Alloc(pIMem, 250);
            if (merged_block) {
                pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN, "PASS: Blocks coalesced successfully, allocated 250 bytes.", sizeof("PASS: Blocks coalesced successfully, allocated 250 bytes.") - 1);
                pIMem->pVTbl->Free(pIMem, merged_block);
            }
            else {
                pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_RED, "FAIL: Coalescing failed, could not allocate 250 bytes.", sizeof("FAIL: Coalescing failed, could not allocate 250 bytes.") - 1);
            }
        }
    }
    y_pos++;

    {
        pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "Test 2: Perfect Fit Block Selection", sizeof("Test 2: Perfect Fit Block Selection") - 1);

        voidptr_t block1 = pIMem->pVTbl->Alloc(pIMem, 250);
        voidptr_t separator1 = pIMem->pVTbl->Alloc(pIMem, 50);
        voidptr_t block2 = pIMem->pVTbl->Alloc(pIMem, 150);
        voidptr_t separator2 = pIMem->pVTbl->Alloc(pIMem, 50);

        if (!block1 || !separator1 || !block2 || !separator2) {
            pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_RED, "Setup Error: Memory allocation failed", sizeof("Setup Error: Memory allocation failed") - 1);
        }
        else {
            pIMem->pVTbl->Free(pIMem, block1);
            pIMem->pVTbl->Free(pIMem, block2);

            voidptr_t test_alloc = pIMem->pVTbl->Alloc(pIMem, 150);

            if (test_alloc == block2) {
                pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN, "PASS: Selected 150-byte block for 150-byte request.", sizeof("PASS: Selected 150-byte block for 150-byte request.") - 1);
            }
            else {
                pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_RED, "FAIL: Incorrect block selected or an error occurred.", sizeof("FAIL: Incorrect block selected or an error occurred.") - 1);
            }
            if (test_alloc) pIMem->pVTbl->Free(pIMem, test_alloc);
        }
        if (separator1) pIMem->pVTbl->Free(pIMem, separator1);
        if (separator2) pIMem->pVTbl->Free(pIMem, separator2);
    }
    y_pos++;

    {
        pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "Test 3: Out of Memory Behavior", sizeof("Test 3: Out of Memory Behavior") - 1);
        ECOMEMORYMANAGER1STATUS mem_status;
        pIMemMgr->pVTbl->get_Status(pIMemMgr, &mem_status);
        uint32_t huge_size = mem_status.totalSize; 

        voidptr_t consume_all = pIMem->pVTbl->Alloc(pIMem, huge_size);

        if (consume_all) {
            pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_RED, "FAIL: Allocated a block larger than available memory.", sizeof("FAIL: Allocated a block larger than available memory.") - 1);
            pIMem->pVTbl->Free(pIMem, consume_all);
        }
        else {
            pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN, "PASS: Correctly returned NULL when requesting a block too large.", sizeof("PASS: Correctly returned NULL when requesting a block too large.") - 1);
        }
    }
    y_pos++;

    {
        pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, "Test 4: Fragmentation Stress Test", sizeof("Test 4: Fragmentation Stress Test") - 1);

        ECOMEMORYMANAGER1STATUS status;
        pIMemMgr->pVTbl->get_Status(pIMemMgr, &status);

        uint32_t filler_size = status.freeSize - 1000;
        voidptr_t filler = pIMem->pVTbl->Alloc(pIMem, filler_size);

        voidptr_t chunks[10];
        int i;
        for (i = 0; i < 10; i++) {
            chunks[i] = pIMem->pVTbl->Alloc(pIMem, 80);
        }

        for (i = 0; i < 10; i += 2) {
            pIMem->pVTbl->Free(pIMem, chunks[i]);
        }

        voidptr_t big_chunk = pIMem->pVTbl->Alloc(pIMem, 200);

        if (!big_chunk) {
            pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN, "PASS: Correctly failed to allocate large block in fragmented memory.", sizeof("PASS: Correctly failed to allocate large block in fragmented memory.") - 1);
        }
        else {
            pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos++, CHARACTER_ATTRIBUTE_FORE_COLOR_RED, "FAIL: Large block was allocated.", sizeof("FAIL: Large block was allocated.") - 1);
            pIMem->pVTbl->Free(pIMem, big_chunk);
        }

        for (i = 1; i < 10; i += 2) {
            if (chunks[i]) pIMem->pVTbl->Free(pIMem, chunks[i]);
        }
        if (filler) pIMem->pVTbl->Free(pIMem, filler);
    }
    y_pos++;

    pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, y_pos, CHARACTER_ATTRIBUTE_FORE_COLOR_CYAN, "TESTS COMPLETED", sizeof("TESTS COMPLETED") - 1);

    while (1) {
        asm volatile ("NOP\n\t" ::: "memory");
    }

    if (pIBus) pIBus->pVTbl->Release(pIBus);
    return 0;
}