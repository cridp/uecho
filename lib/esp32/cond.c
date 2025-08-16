/******************************************************************
 *
 * uEcho for C
 *
 * Copyright (C) The uecho Authors 2015
 *
 * This is licensed under BSD-style license, see file COPYING.
 *
 ******************************************************************/

#include <uecho/util/cond.h>
#include <uecho/util/mutex.h>

#include "freertos/FreeRTOS.h"

#include "freertos/event_groups.h"

#define UECHO_COND_BIT (1UL << 0UL)


/****************************************
 * uecho_cond_new
 ****************************************/

uEchoCond* uecho_cond_new(void)
{
  uEchoCond* cond;

  cond = (uEchoCond*)malloc(sizeof(uEchoCond));

  if (!cond)
    return NULL;

  cond->event_group = xEventGroupCreate();
  if (cond->event_group == NULL) {
    free(cond);
    return NULL;
  }

  return cond;
}

/****************************************
 * uecho_cond_delete
 ****************************************/

bool uecho_cond_delete(uEchoCond* cond)
{
  if (!cond)
    return false;

  vEventGroupDelete(cond->event_group);
  free(cond);

  return true;
}

/****************************************
 * uecho_cond_wait
 ****************************************/

bool uecho_cond_wait(uEchoCond* cond, uEchoMutex* mutex, uint32_t timeout_ms)
{
  if (!cond || !mutex)
    return false;

  // Unlock the mutex before waiting
  uecho_mutex_unlock(mutex);

  TickType_t ticks_to_wait = (timeout_ms == 0) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
  EventBits_t bits = xEventGroupWaitBits(
      cond->event_group,
      UECHO_COND_BIT,
      pdTRUE, // Clear the bit on exit
      pdFALSE, // Wait for any bit (we only have one)
      ticks_to_wait);

  // Re-lock the mutex after waking up
  uecho_mutex_lock(mutex);

  return ((bits & UECHO_COND_BIT) != 0);
}

/****************************************
 * uecho_cond_signal
 ****************************************/

bool uecho_cond_signal(uEchoCond* cond)
{
  if (!cond)
    return false;

  BaseType_t ret = xEventGroupSetBits(cond->event_group, UECHO_COND_BIT);
  return (ret == pdPASS);
}
