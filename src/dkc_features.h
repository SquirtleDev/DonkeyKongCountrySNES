#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
struct SDL_Window;
union SDL_Event;
#include "display_layout.h"
#include "frame_views.h"
#include "desktop/hires_present.h"
void DkcFeaturesInit(void);
bool DkcSidebarEnabled(void);
void DkcPrepareFrame(int drawable_w,int drawable_h,int *frame_w,int *frame_h);
int DkcDrawFrame(uint8_t *dst,size_t pitch,const uint8_t *field,int frame_w,int frame_h,double alpha);
int DkcDrawHiresFrame(uint8_t *dst,size_t pitch,const SnesHiresField *field,int frame_w,int frame_h,double alpha);
int DkcPresentFrame(const uint8_t *field,int field_w,int field_h,int drawable_w,int drawable_h,SnesDesktopPresentSurface *out_surface);
void DkcComputeViewport(int frame_w,int frame_h,int drawable_w,int drawable_h,SnesDisplayViewport *viewport);
void DkcAttachWindow(struct SDL_Window *window);
int DkcWindowBaseWidth(int frame_w);
int DkcWindowBaseHeight(void);
int DkcHandleEvent(const union SDL_Event *event);
bool DkcFrameBegin(uint32_t *inputs);
void DkcFrameEnd(void);
void DkcHaptic(int strength); /* 1 button, 2 hit; iOS bridge / no-op elsewhere */
