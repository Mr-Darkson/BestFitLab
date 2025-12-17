/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoMemoryManager1Lab
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию компонента CEcoMemoryManager1Lab
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

 #ifndef __C_ECO_MEMORY_MANAGER_1_LAB_H__
 #define __C_ECO_MEMORY_MANAGER_1_LAB_H__
 
 #include "IEcoMemoryManager1.h"
 #include "IEcoSystem1.h"
 #include "IdEcoMemoryManager1.h"
 #include "IEcoVirtualMemory1.h"
 
 #ifdef ECO_BCM283X
 #include "IdEcoIPCCMailbox1.h"
 #include "DefEcoIPCCMailbox1BCM283x.h"
 #endif
 
 typedef struct MemoryHeader {
     struct MemoryHeader* next;
     uint32_t size;
 } MemoryHeader;
 
 typedef struct CEcoMemoryManager1Lab_623E1838 {
 
     IEcoMemoryManager1VTbl* m_pVTblIMgr;
 
     IEcoMemoryAllocator1VTbl* m_pVTblIMem;
 
     IEcoVirtualMemory1VTbl* m_pVTblIVirtual;
 
     uint32_t m_cRef;
 
     void (*DataAbortHandler)(void);
 
     IEcoMemoryAllocator1* m_pIBusMem;
 
     IEcoSystem1* m_pISys;
 
     IEcoMemoryManager1* m_pIMemMgr;
     IEcoMemoryAllocator1* m_pIMem;
 
 #ifdef ECO_BCM283X
     IEcoIPCCMailbox1* m_pIProperty;
 #endif
 
     uint32_t m_iBlockNum;
     uint32_t m_iHeapSize;
     uint32_t m_iAllocSize;
     char_t* m_pHeapStart;
     char_t* m_pHeapBreak;
     char_t* m_pHeapEnd;
     uint8_t m_mutex;
 
     MemoryHeader* m_pFreeList;
 
 } CEcoMemoryManager1Lab_623E1838, *CEcoMemoryManager1Lab_623E1838Ptr;
 
 int16_t ECOCALLMETHOD initCEcoMemoryManager1Lab_623E1838(/*in*/ IEcoMemoryManager1Ptr_t me, /* in */ IEcoUnknown *pIUnkSystem);
 int16_t ECOCALLMETHOD createCEcoMemoryManager1Lab_623E1838(/* in */ IEcoUnknown* pIUnkSystem, /* in */ IEcoUnknown* pIUnkOuter, /* out */ IEcoMemoryManager1Ptr_t* ppIMemMgr);
 void ECOCALLMETHOD deleteCEcoMemoryManager1Lab_623E1838(/* in */ IEcoMemoryManager1Ptr_t pIMemMgr);
 
 #endif /* __C_ECO_MEMORY_MANAGER_1_LAB_H__ */