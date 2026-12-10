//=============================================================================
// Spellcross various graphics processing stuff.
// 
// This code is part of Spellcross Map Editor project.
// (c) 2022 - 2026, Stanislav Maslan, s.maslan@seznam.cz
// url: https://github.com/smaslan/spellcross-map-edit
// Distributed under MIT license, https://opensource.org/licenses/MIT.
//=============================================================================
#pragma once

//#include "sprites.h"
#include <vector>
#include <map>
#include <string>
#include "cstdint"

#include <wx/rawbmp.h>

#include "graphics.h"

// forward refs
class AnimPNM;
class SpellPalette;


class SpellGraphicItem
{
public:
	int x_size;
	int y_size;
	int x_ofs;
	int y_ofs;
	bool is_transparent; // color #0 is tranparancy?
	std::string name; // no extension
	std::string full_name; // with extension if exists
	std::vector<uint8_t> pixels;
	SpellPalette* palette;
	//uint8_t (*pal)[3];

	// auxiliary data
	struct {
		int x_offset;
		int y_offset;
	} aux;
	

	void Clear();
	uint8_t *GetPixels(int y = 0, int x = 0);
	int Render(uint8_t *buf,uint8_t* buf_end,int buf_x_size,int x_pos,int y_pos,int in_black=false,int* y_buffer=NULL);
	wxBitmap* Render(int x_size=-1,int y_size=-1,bool transparent=false,bool invert=false,double gamma=1.0);
	wxBitmap* Render(bool transparent,bool invert=false,double gamma=1.0);
	wxCursor* RenderCUR(bool is_grayscale=true);	
	int Encode(wxBitmap &bmp,std::vector<ImgQuantize::Pixel> &buffer, bool preproc_only=true, std::string name="",
		SpellPalette *target_pal=NULL,double gamma=1.0,double chroma=0.0,double hue=0.0,
		int x_res_size=0,int y_res_size=0,wxImageResizeQuality resampling_mode=wxIMAGE_QUALITY_BICUBIC,
		int dither_dist=0,int alpha_threshold=128,int *shadow_color=NULL,uint8_t shadow_index=0,
		bool hud_pixel=false, int hud_pixel_x=0, int hud_pixel_y=0, int hud_pixel_color=0);
	int RenderMask(uint8_t* buf,uint8_t* buf_end);
	int ExportInfo(std::wstring path,std::wstring image_name);
	int Export(std::wstring path);
	std::string GetColorRangeString();
	int GetFirstPixel(int &x, int &y);
};

class SpellProjectile
{
public:
	char name[13];
	SpellGraphicItem* glyphs[16];
	SpellProjectile(SpellGraphicItem *glyph);
	int Insert(SpellGraphicItem *glyph);
	int Check();
	SpellGraphicItem* GetGlyph(double angle);
};

// generic graphic resource
class SpellGraphics
{
private:
	std::vector<SpellGraphicItem*> items;	
	std::vector<SpellProjectile> projectiles;
	
public:
	std::vector<std::string> m_info_res;
	std::vector<AnimPNM*> m_pnms;
	
	SpellGraphics();
	~SpellGraphics();
	void Clear();
	int AddRaw(uint8_t *data, int dlen, int x_size, int y_size, const char *name,SpellPalette *pal,int is_solid=false);
	int AddICO(uint8_t* data,int dlen,const char* name,SpellPalette* pal,bool is_solid=true);
	int AddCUR(uint8_t* data,int dlen,const char* name,SpellPalette* pal);
	int AddLED(int color,const char* name,SpellPalette* pal);
	int Count();
	SpellGraphicItem *GetResource(int index);
	SpellGraphicItem* GetResource(std::string& name);
	SpellGraphicItem *GetResource(const char *name);
	std::map<int,std::string> GetResourceMap();
	std::map<int,std::string> GetUnitGlyphsMap();
	
	wxCursor* RenderCUR(const char* name);

	// PNM animations	
	int AddPNM(uint8_t* data,int dlen,const char* name);
	AnimPNM* GetPNM(std::string& name);
	AnimPNM *GetPNM(const char *name);
	std::map<int,std::string> GetPNMmap();

	// direct links to common items
	SpellGraphicItem *wm_hud;
	SpellGraphicItem *wm_hud_enemy;
	SpellGraphicItem *wm_hud_sides;
	SpellGraphicItem* wm_hud_overlay;
	SpellGraphicItem* wm_form[3];
	SpellGraphicItem* red_led_off;
	SpellGraphicItem* red_led_on;
	SpellGraphicItem* yellow_led_on;
	SpellGraphicItem* wm_exp_mark;
	SpellGraphicItem* wm_freeze;
	SpellGraphicItem* wm_paralyze;
	SpellGraphicItem* wm_btn_idle;
	SpellGraphicItem* wm_btn_hover;
	SpellGraphicItem* wm_btn_press;
	SpellGraphicItem* wm_glyph_air;
	SpellGraphicItem* wm_glyph_center_unit;
	SpellGraphicItem* wm_glyph_down;
	SpellGraphicItem* wm_glyph_up;
	SpellGraphicItem* wm_glyph_radar_down;
	SpellGraphicItem* wm_glyph_radar_up;
	SpellGraphicItem* wm_glyph_end_turn;
	SpellGraphicItem* wm_glyph_goto_unit;
	SpellGraphicItem* wm_glyph_ground;
	SpellGraphicItem* wm_glyph_map;
	SpellGraphicItem* wm_glyph_heal;
	SpellGraphicItem* wm_glyph_unit_info;
	SpellGraphicItem* wm_glyph_next;
	SpellGraphicItem* wm_glyph_options;
	SpellGraphicItem* wm_glyph_next_unused;
	SpellGraphicItem* wm_glyph_retreat;
	SpellGraphicItem* wm_glyph_end_placement;
	SpellGraphicItem* wm_glyph_info;
	SpellGraphicItem* wm_glyph_place_unit;

	SpellGraphicItem* wm_sel_tab;
	SpellGraphicItem* wm_sel_attack;
	SpellGraphicItem* wm_sel_move;
	SpellGraphicItem* wm_sel_upper;
	SpellGraphicItem* wm_sel_lower;
	SpellGraphicItem* wm_sel_select;

	SpellGraphicItem* wm_frame_horz;
	SpellGraphicItem* wm_frame_vert;
	SpellGraphicItem* wm_frame_corner;

	SpellGraphicItem* wm_map_opt_frame;
	SpellGraphicItem* wm_map_opt_btn_disabled;
	SpellGraphicItem* wm_map_opt_btn_idle;
	SpellGraphicItem* wm_map_opt_btn_hover;
	SpellGraphicItem* wm_map_opt_btn_down;	

	SpellGraphicItem* wm_map_units_list;

	SpellGraphicItem* inf_panel;

	SpellGraphicItem* bm_info_panel;
	SpellGraphicItem* bm_research_panel;
	SpellGraphicItem* bm_mission_info_panel;

	wxCursor* cur_pointer;
	wxCursor* cur_wait;
	wxCursor* cur_move;
	wxCursor* cur_select;
	wxCursor* cur_question;
	wxCursor* cur_attack_down;
	wxCursor* cur_attack_up;
	wxCursor* cur_attack_up_down;

	AnimPNM* pnm_sipka;

	// projectile lists
	int SortProjectiles();
	SpellProjectile* GetProjectile(std::string& name);
	SpellProjectile *GetProjectile(const char *name);
	std::map<int,std::string> GetProjectilesMap();
};

