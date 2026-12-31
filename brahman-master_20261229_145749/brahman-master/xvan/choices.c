
/************************************************************************/
/* Copyright (c) 2016 - 2020 Marnix van den Bos.                        */
/*                                                                      */
/* <marnix.home@gmail.com>                                              */
/*                                                                      */
/* This file is part of XVAN, an Interactive Fiction authoring system.  */
/*                                                                      */
/* XVAN is free software: you can redistribute it and/or modify         */
/* it under the terms of the GNU General Public License as published by */
/* the Free Software Foundation, version 3.                             */
/*                                                                      */
/* XVAN is distributed in the hope that it will be useful,              */
/* but WITHOUT ANY WARRANTY; without even the implied warranty of       */
/* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the        */
/* GNU General Public License for more details.                         */
/*                                                                      */
/* You should have received a copy of the GNU General Public License    */
/* along with XVAN.  If not, see <http://www.gnu.org/licenses/>.        */
/*                                                                      */
/************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "keyword.h"
#include "typedefs.h"
#include "json.h"
#include "ifi.h"
#include "choices.h"

#include "ifiglue.h"

/*************************/
/* Function declarations */
/*************************/

int32_t UpdateChoicesMenu(char*);


/************************/
/* Function definitions */
/************************/

int32_t UpdateChoicesMenu(char *response_txt)
{
  int          i      = 0;
  int          size   = nr_of_locs + nr_of_objs;
  size_t       len    = 0;
  int32_t      *list  = NULL;
  resultStruct result = {OK, NONE, OK};
  kvPair       kv     = {NULL, {0, NULL, 0, 0}};
  usrActionRec dummy_rec;

  if (size <= 0)
    return(ERROR);

  list = (int32_t *) malloc((size_t) size * sizeof(*list));
  if (list == NULL)
    return(ERROR);

  InitUsrActionRec(&dummy_rec);

  if (!ContList(curr_loc, list, CURR_LOC)) {
    free(list);
    return(ERROR);
  }

  ResetString(json_msg_from_story);

  if (story_info.play_mode == CHOICE_MODE) {
    PrintString("{\"choice\":{\"text\":\"What do you want to do next?\",\"choice\":[", 1);
  }
  else {
    PrintString("{\"choice\":{\"text\":\"Suggestions:\", \"choice\":[", 1);
  }

  while (i < size && list[i] != NO_ID) {
    result = XeqTrigger(list[i], CHOICE, &dummy_rec, 0);

    switch (result.tag) {
      case QUIT:
        free(list);
        return(QUIT);

      case DISAGREE:
        free(list);
        return(OK);

      default:
        break;
    }

    i++;
  }

  free(list);

  len = strlen(json_msg_from_story);
  if (len > 0 && json_msg_from_story[len - 1] == ',')
    json_msg_from_story[len - 1] = '\0';

  PrintString("]}}", 1);
  ifi_emitResponse(json_msg_from_story);

  GetAddtlInput(&kv, "", IFI_REQ_COMMAND, 0);

  strncpy(response_txt, kv.value.textstring, INPUT_LINE_LEN);
  response_txt[INPUT_LINE_LEN] = '\0';

  return(OK);
}
