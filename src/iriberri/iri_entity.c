#include <iriberri.h>
#include <stdlib.h>

void IriEntity_Draw(IriScene* p_scene, IriEntity* p_entity, IriTime ticks)
{
    IRI_ASSERT(p_scene != NULL);
    if (p_entity == NULL)
    {
        return;
    }

    p_scene->CurrentLocation.x += p_entity->Location.x;
    p_scene->CurrentLocation.y += p_entity->Location.y;

    if (p_entity->OnDrawEntity)
    {
        p_entity->OnDrawEntity(p_scene, ticks);
    }

    if (p_entity->pChild)
    {
        IriEntity* p_cur = p_entity->pChild;

        while (p_cur != NULL)
        {
            IriEntity_Draw(p_scene, p_cur, ticks);
            p_cur = p_cur->pNext;
        }
    }

    p_scene->CurrentLocation.x -= p_entity->Location.x;
    p_scene->CurrentLocation.y -= p_entity->Location.y;
}

void IriEntity_AddChild(IriScene* p_scene, IriEntity* p_newEntity, IriEntity* p_parentEntity)
{
    IRI_ASSERT(p_scene != NULL);

    if (p_newEntity == NULL)
    {
        return;
    }

    IRI_ASSERT(p_newEntity->pParent == NULL);
    IRI_ASSERT(p_newEntity->pNext == NULL);
    IRI_ASSERT(p_newEntity->pPrev == NULL);

    if (p_parentEntity == NULL)
    {
        p_parentEntity = &p_scene->Root;
    }
    p_newEntity->pParent = p_parentEntity;
    if (p_parentEntity->pChild == NULL)
    {
        p_parentEntity->pChild = p_newEntity;
        p_newEntity->pNext = NULL;
        p_newEntity->pPrev = NULL;
    }
    else
    {
        IriEntity* p_cur = p_parentEntity->pChild;
        while (p_cur->pNext != NULL)
        {
            p_cur = p_cur->pNext;
        }
        p_cur->pNext = p_newEntity;
        p_newEntity->pNext = NULL;
        p_newEntity->pPrev = p_cur;
        
    }
}

void IriEntity_AddAfter(IriScene* p_scene, IriEntity* p_newEntity, IriEntity* p_prevEntity)
{
    IRI_ASSERT(p_scene != NULL);
    IRI_ASSERT(p_prevEntity != NULL);

    if (p_newEntity == NULL)
    {
        return;
    }

    IRI_ASSERT(p_newEntity->pParent == NULL);
    IRI_ASSERT(p_newEntity->pNext == NULL);
    IRI_ASSERT(p_newEntity->pPrev == NULL);

    p_newEntity->pParent = p_prevEntity->pParent;
    p_newEntity->pNext = p_prevEntity->pNext;
    p_newEntity->pPrev = p_prevEntity;
    if (p_prevEntity->pNext)
    {
        p_prevEntity->pNext->pPrev = p_newEntity;
    }
    p_prevEntity->pNext = p_newEntity;
}

void IriEntity_Delete(IriScene* p_scene, IriEntity* p_entity)
{
    IRI_ASSERT(p_scene != NULL);

    if (p_entity == NULL)
    {
        return;
    }

    if (p_entity->pParent == NULL)
    {
        IRI_ASSERT(p_entity->pNext == NULL);
        IRI_ASSERT(p_entity->pPrev == NULL);
        return;
    }

    while (p_entity->pChild != NULL)
    {
        IriEntity_Delete(p_scene, p_entity->pChild);
    }

    if (p_entity->pParent->pChild == p_entity)
    {
        p_entity->pParent->pChild = p_entity->pNext;
        IRI_ASSERT(p_entity->pPrev == NULL);
        if (p_entity->pNext != NULL)
        {
            p_entity->pNext->pPrev = NULL;
        }
    }
    else if (p_entity->pNext == NULL)
    {
        IRI_ASSERT(p_entity->pPrev != NULL);
        p_entity->pPrev->pNext = NULL;
    }
    else
    {
        IRI_ASSERT(p_entity->pNext != NULL);
        IRI_ASSERT(p_entity->pPrev != NULL);
        p_entity->pPrev->pNext = p_entity->pNext;
        p_entity->pNext->pPrev = p_entity->pPrev;
    }

    p_entity->pParent = NULL;
    p_entity->pNext = NULL;
    p_entity->pPrev = NULL;
}
