/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoMemoryAllocator1
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов IEcoMemoryAllocator1
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2016 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

 #include "IEcoSystem1.h"
 #include "CEcoMemoryManager1Lab.h"
 
 #define ALIGN_SIZE(size) (((size) + 15) & ~15)
 #define HEADER_SIZE (ALIGN_SIZE(sizeof(MemoryHeader)))
 

 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ uint32_t size);
 void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv);
 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv, /* in */ uint32_t size);
 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ voidptr_t pvSrc, /* in */ uint32_t size);
 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ char_t Fill, /* in */ uint32_t size);
 int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv1, /* in */ voidptr_t pv2, /* in */ uint32_t size);
 
 
 /*
  *
  * <сводка>
  *   Функция QueryInterface
  * </сводка>
  *
  * <описание>
  *   Функция QueryInterface для интерфейса IEcoMemoryAllocator1
  * </описание>
  *
  */
 int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_QueryInterface(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
     CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
 
     if (me == 0 || ppv == 0) {
         return ERR_ECO_POINTER;
     }
 
     if ( IsEqualUGUID(riid, &IID_IEcoMemoryManager1) ) {
         *ppv = &pCMe->m_pVTblIMgr;
         pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
     }
     else if ( IsEqualUGUID(riid, &IID_IEcoMemoryAllocator1) ) {
         *ppv = &pCMe->m_pVTblIMem;
         pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
     }
     else if ( IsEqualUGUID(riid, &IID_IEcoVirtualMemory1) ) {
         *ppv = &pCMe->m_pVTblIVirtual;
         pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
     }
     else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
         *ppv = &pCMe->m_pVTblIMgr;
         pCMe->m_pVTblIMgr->AddRef((IEcoMemoryManager1*)pCMe);
     }
     else {
         *ppv = 0;
         return ERR_ECO_NOINTERFACE;
     }
 
     return ERR_ECO_SUCCESES;
 }
 
 /*
  *
  * <сводка>
  *   Функция AddRef
  * </сводка>
  *
  * <описание>
  *   Функция AddRef для интерфейса IEcoMemoryAllocator1
  * </описание>
  *
  */
 uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_AddRef(/* in */ IEcoMemoryAllocator1Ptr_t me) {
     CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
 
     if (me == 0 ) {
         return -1;
     }
 
     return atomicincrement_int32_t(&pCMe->m_cRef);
 }
 
 /*
  *
  * <сводка>
  *   Функция Release
  * </сводка>
  *
  * <описание>
  *   Функция Release для интерфейса IEcoMemoryAllocator1
  * </описание>
  *
  */
 uint32_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Release(/* in */ IEcoMemoryAllocator1Ptr_t me) {
     CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
 
     if (me == 0 ) {
         return -1;
     }
 
     atomicdecrement_int32_t(&pCMe->m_cRef);
 
     if ( pCMe->m_cRef == 0 ) {
         deleteCEcoMemoryManager1Lab_623E1838((IEcoMemoryManager1*)pCMe);
         return 0;
     }
     return pCMe->m_cRef;
 }
 
 /*
  *
  * <сводка>
  *   Функция Alloc
  * </сводка>
  *
  * <описание>
  *   Реализация алгоритма Best Fit
  * </описание>
  *
  */
 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Alloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ uint32_t size) {
    CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
    MemoryHeader *p, *prevp;
    MemoryHeader *best_fit = 0, *best_fit_prev = 0;
    uint32_t required_size;
    uint32_t smallest_diff = 0xFFFFFFFF;

    if (size == 0) {
        return 0;
    }

    required_size = ALIGN_SIZE(size) + HEADER_SIZE;

    prevp = 0;
    for (p = pCMe->m_pFreeList; p != 0; prevp = p, p = p->next) {
        if (p->size >= required_size) {
            uint32_t diff = p->size - required_size;
            if (diff < smallest_diff) {
                smallest_diff = diff;
                best_fit = p;
                best_fit_prev = prevp;
                if (diff == 0) break; 
            }
        }
    }

    if (best_fit == 0) {
        return 0;
    }
	
    if (best_fit->size >= required_size + HEADER_SIZE + 16) {
        MemoryHeader* new_block = (MemoryHeader*)((char_t*)best_fit + required_size);
        new_block->size = best_fit->size - required_size;
        new_block->next = best_fit->next;
        best_fit->size = required_size;
		
        if (best_fit_prev != 0) {
            best_fit_prev->next = new_block;
        } else {
            pCMe->m_pFreeList = new_block;
        }

    } else {
        if (best_fit_prev != 0) {
            best_fit_prev->next = best_fit->next;
        } else {
            pCMe->m_pFreeList = best_fit->next;
        }
    }

    pCMe->m_iAllocSize += best_fit->size;
    pCMe->m_iBlockNum++;

    return (void*)((char_t*)best_fit + HEADER_SIZE);
 }
 
 /*
  *
  * <сводка>
  *   Функция Free
  * </сводка>
  *
  * <описание>
  *   Освобождение памяти с объединением соседних свободных блоков
  * </описание>
  *
  */
 void ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Free(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv) {
     CEcoMemoryManager1Lab_623E1838* pCMe = (CEcoMemoryManager1Lab_623E1838*)((uint64_t)me - sizeof(voidptr_t));
     MemoryHeader *block_to_free, *current, *prev;

     if (pv == 0) {
         return;
     }

     block_to_free = (MemoryHeader*)((char_t*)pv - HEADER_SIZE);

     pCMe->m_iAllocSize -= block_to_free->size;
     pCMe->m_iBlockNum--;

     prev = 0;
     current = pCMe->m_pFreeList;
     while (current != 0 && current < block_to_free) {
         prev = current;
         current = current->next;
     }

     // Now, insert the block into the list
     if (prev == 0) {
         pCMe->m_pFreeList = block_to_free;
     } else {
         prev->next = block_to_free;
     }
     block_to_free->next = current;

     // Attempt to coalesce with the next block
     if (current != 0 && ((char_t*)block_to_free + block_to_free->size) == (char_t*)current) {
         block_to_free->size += current->size;
         block_to_free->next = current->next;
     }

     // Attempt to coalesce with the previous block
     if (prev != 0 && ((char_t*)prev + prev->size) == (char_t*)block_to_free) {
         prev->size += block_to_free->size;
         prev->next = block_to_free->next;
     }
 }
 
 /*
  *
  * <сводка>
  *   Функция Realloc
  * </сводка>
  *
  * <описание>
  *   Перераспределение памяти
  * </описание>
  *
  */
 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Realloc(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv, /* in */ uint32_t size) {
     void* newPtr = 0;
     MemoryHeader* header;
     uint32_t oldSize;
 
     if (pv == 0) {
         return CEcoMemoryAllocator1Lab_623E1838_Alloc(me, size);
     }
     
     if (size == 0) {
         CEcoMemoryAllocator1Lab_623E1838_Free(me, pv);
         return 0;
     }
 
     header = (MemoryHeader*)((char_t*)pv - HEADER_SIZE);
     oldSize = header->size - HEADER_SIZE;
 
     if (size <= oldSize) {
         return pv;
     }
 
     newPtr = CEcoMemoryAllocator1Lab_623E1838_Alloc(me, size);
     if (newPtr != 0) {
         CEcoMemoryAllocator1Lab_623E1838_Copy(me, newPtr, pv, oldSize);
         CEcoMemoryAllocator1Lab_623E1838_Free(me, pv);
     }
 
     return newPtr;
 }
 
 /*
  *
  * <сводка>
  *   Функция Copy
  * </сводка>
  *
  * <описание>
  *   Копирование памяти
  * </описание>
  *
  */
 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Copy(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ voidptr_t pvSrc, /* in */ uint32_t size) {
     char_t* dst = (char_t*)pvDst;
     char_t* src = (char_t*)pvSrc;
     uint32_t i;
 
     if (dst == 0 || src == 0) {
         return 0;
     }
 
     for (i = 0; i < size; i++) {
         dst[i] = src[i];
     }
 
     return pvDst;
 }
 
 /*
  *
  * <сводка>
  *   Функция Fill
  * </сводка>
  *
  * <описание>
  *   Заполнение памяти значением
  * </описание>
  *
  */
 void* ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Fill(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pvDst, /* in */ char_t Fill, /* in */ uint32_t size) {
     char_t* dst = (char_t*)pvDst;
     uint32_t i;
 
     if (dst == 0) {
         return 0;
     }
 
     for (i = 0; i < size; i++) {
         dst[i] = Fill;
     }
 
     return pvDst;
 }
 
 /*
  *
  * <сводка>
  *   Функция Compare
  * </сводка>
  *
  * <описание>
  *   Сравнение памяти
  * </описание>
  *
  */
 int16_t ECOCALLMETHOD CEcoMemoryAllocator1Lab_623E1838_Compare(/* in */ IEcoMemoryAllocator1Ptr_t me, /* in */ voidptr_t pv1, /* in */ voidptr_t pv2, /* in */ uint32_t size) {
     char_t* p1 = (char_t*)pv1;
     char_t* p2 = (char_t*)pv2;
     uint32_t i;
 
     if (p1 == 0 || p2 == 0) {
         return 0;
     }
 
     for (i = 0; i < size; i++) {
         if (p1[i] != p2[i]) {
             return (p1[i] - p2[i]);
         }
     }
 
     return 0;
 }