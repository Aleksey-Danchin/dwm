#include <X11/XF86keysym.h>

/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 2;        /* border pixel of windows */
static const unsigned int snap      = 24;       /* snap pixel */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
/* Status text: show on every monitor, or pin to statusmon (0 = first monitor;
 * -1 = selected monitor). */
static const int statusall          = 1;
static const int statusmon          = -1;
static const char *fonts[]          = { "monospace:size=15", "Symbols Nerd Font:size=15" };
static const char dmenufont[]       = "monospace:size=12";
static const int gap                = 10;        /* gap from screen edges for the bar and tiled windows */
static const char col_bg[]          = "#1a1b26";
static const char col_bg_alt[]      = "#414868";
static const char col_fg[]          = "#c0caf5";
static const char col_fg_sel[]      = "#1a1b26";
static const char col_accent[]      = "#8be9fd";
static const char *colors[][3]      = {
	/*               fg         bg         border   */
	[SchemeNorm] = { col_fg,     col_bg,     col_bg_alt },
	[SchemeSel]  = { col_fg_sel, col_accent, col_accent },
};

/* tagging */
static const char *tags[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class      instance    title       tags mask     isfloating   monitor */
	{ "Gimp",     NULL,       NULL,       0,            1,           -1 },
	// { "firefox",  NULL,       NULL,       1 << 8,       0,           -1 },
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen = 1; /* 1 will force focus on the fullscreen window */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },    /* first entry is default */
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* key definitions */
#define MODKEY Mod1Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[8]; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-fn", dmenufont, "-nb", col_bg, "-nf", col_fg, "-sb", col_accent, "-sf", col_fg_sel, NULL };
static const char *termcmd[]  = { "kitty", NULL };
static const char *roficmd[] = { "rofi", "-show", "drun", "-show-icons", NULL };

/* Volume control (PipeWire) */
#define VOLUME_REFRESH "; /usr/bin/pkill -RTMIN+3 -x dwmblocks"
#define BRIGHTNESS_REFRESH "; /usr/bin/pkill -RTMIN+2 -x dwmblocks"
/* Keyboard layout / Caps Lock refresh */
static const char *keyboardrefresh[] = { "/bin/sh", "-c", "/usr/bin/pkill -RTMIN+9 -x dwmblocks", NULL };

static const char *upvol[]   = { "/bin/sh", "-c", "/usr/bin/wpctl set-volume -l 1.0 @DEFAULT_AUDIO_SINK@ 5%+" VOLUME_REFRESH, NULL };
static const char *downvol[] = { "/bin/sh", "-c", "/usr/bin/wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-" VOLUME_REFRESH, NULL };
static const char *mutevol[] = { "/bin/sh", "-c", "/usr/bin/wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle" VOLUME_REFRESH, NULL };

/* Brightness control */
static const char *brupcmd[]   = { "/bin/sh", "-c", "/usr/bin/brightnessctl set 8%+" BRIGHTNESS_REFRESH, NULL };
static const char *brdowncmd[] = { "/bin/sh", "-c", "/usr/bin/brightnessctl set 8%-" BRIGHTNESS_REFRESH, NULL };

static void
viewadjacent(const Arg *arg)
{
	int i, curtags;
	int seltag = 0;
	Arg a;

	curtags = selmon->tagset[selmon->seltags];
	for (i = 0; i < LENGTH(tags); i++) {
		if (curtags & (1 << i)) {
			seltag = i;
			break;
		}
	}

	seltag = (seltag + arg->i) % (int)LENGTH(tags);
	if (seltag < 0)
		seltag += LENGTH(tags);

	a.ui = (1 << seltag);
	view(&a);
}

static const Key keys[] = {
	/* modifier                     key        function        argument */
	// { MODKEY,                       XK_p,      spawn,          {.v = dmenucmd } },
	// { MODKEY|ShiftMask,             XK_Return, spawn,          {.v = termcmd } },
	{ Mod1Mask,                     XK_F2,     spawn,          {.v = roficmd } },
	{ ControlMask|Mod1Mask,         XK_t,      spawn,          {.v = termcmd } },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },
	{ MODKEY,                       XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY,                       XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY,                       XK_Return, zoom,           {0} },
	{ MODKEY,                       XK_Tab,    view,           {0} },
	{ MODKEY|ControlMask,           XK_c,      killclient,     {0} },
	{ MODKEY,                       XK_t,      setlayout,      {.v = &layouts[0]} },
	{ MODKEY,                       XK_f,      setlayout,      {.v = &layouts[1]} },
	{ MODKEY,                       XK_m,      setlayout,      {.v = &layouts[2]} },
	{ MODKEY,                       XK_space,  setlayout,      {0} },
	{ MODKEY|ShiftMask,             XK_space,  togglefloating, {0} },
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ControlMask,           XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ControlMask,           XK_period, tagmon,         {.i = +1 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	// { MODKEY|ShiftMask,             XK_q,      quit,           {0} },
	{ ControlMask|Mod1Mask,         XK_BackSpace, quit,        {0} },
	{ 0, XF86XK_AudioLowerVolume,   spawn,     {.v = downvol } },
	{ 0, XF86XK_AudioMute,          spawn,     {.v = mutevol } },
	{ 0, XF86XK_AudioRaiseVolume,   spawn,     {.v = upvol } },
	{ 0, XF86XK_MonBrightnessUp,    spawn,     {.v = brupcmd } },
	{ 0, XF86XK_MonBrightnessDown,  spawn,     {.v = brdowncmd } },
	{ MODKEY|ControlMask,           XK_Left,   viewadjacent,   {.i = -1} },
	{ MODKEY|ControlMask,           XK_Right,  viewadjacent,   {.i = +1} },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};
