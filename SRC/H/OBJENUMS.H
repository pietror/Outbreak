

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 26-APR-95 17:12 */
/* Event Codes                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum EventCodes
{
	evMouseDown	= 0x00000001,
	evMouseUp	= 0x00000002,
	evMouseMove	= 0x00000004,
	evMouseAuto	= 0x00000008,

	evKeyDown	= 0x00000010,
	evKeyUp		= 0x00000020,
	evKeyAuto	= 0x00000040,

	evVsync		= 0x00000080,

	evCommand   = 0x00000100,
	evBroadcast = 0x00000200,

//next free:	= 0x00010000,

};

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 26-APR-95 17:12 */
/* Event Masks                                                               */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum EventMasks
{
	evNothing   = 0,
	evMouse     = evMouseDown | evMouseUp | evMouseMove | evMouseAuto,
	evKeyboard  = evKeyDown | evKeyUp | evKeyAuto,
	evMessage   = 0x0000FF00,

    positionalEvents    = evMouse,
    focusedEvents       = evKeyboard | evCommand,

};

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 26-APR-95 17:12 */
/* Mouse button state masks                                                  */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum mbMasks
{
	mbLeftButton  = 0x01,
	mbRightButton = 0x02,
};


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 26-APR-95 17:12 */
/* Standard command codes                                                    */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum CommandCodes
{
    cmQuit			= -2,
    cmClose			= -3,
    cmNpcCtrl		= -4,
    cmObjCtrl		= -5,

};

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 18-MAY-95 08:59 */
/* Object command codes                                                      */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum objCommandCodes
{
	objcmdNone		= 0,
	objcmdLeft		= 0x00000001,
	objcmdRight		= 0x00000002,
	objcmdForward	= 0x00000004,
	objcmdBackward	= 0x00000008,

	objcmdDrawWpn	= 0x00000010,
	objcmdShot		= 0x00000020,
};

enum animTypes
{
	animNone,
	animCountUp,
	animCountUpEnd,
	animCountDown,
	animCountDownEnd,
};

enum animManWhat
{
	animStandStill,
	animDraw,
	animUndraw,
	animStandDraw,
};



//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 26-APR-95 17:12 */
/* SWindow palette entries                                                   */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum WindowTypes
{
    winNone			= 0,
    winStatLine	    = 1,
    winShape	    = 2,
    winShapeFrame   = 3,
    winFrame	    = 4,
};

//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 06-MAY-95 00:39 */
/* Node Types                                                                */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum NodeTypes
{
	nodeTile,
	nodeAnimatedTile,

	nodeObject,
};


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 11-MAY-95 02:56 */
/* Resource File Types                                                       */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum ResTypes
{
	resTypeNone,
	resTypeString,
	resTypeShape,
	resTypeRaw,

};


//
/*---------------------------------------------------------------------------*/
/*                                                  Created: 30-APR-95 21:19 */
/* KeyScanCodes                                                              */
/*                                                                           */
/*---------------------------------------------------------------------------*/
enum KeyScanCodes
{
	keySysReq		= 0x54,
	keyEsc			= 0x01,

	keyCtrl			= 0x1d,
	keyLCtrl		= 0x1d,
	keyRCtrl		= 0x1d,                 // 0xe0 0x1d !!!!

	keyAlt			= 0x38,
	keyLAlt			= 0x38,
	keyRAlt			= 0x38,					// 0xe0 0x38

	keyLShift		= 0x2a,
	keyRShift		= 0x36,

	keySpace		= 0x39,

	keyLeft			= 0x4b,
	keyRight		= 0x4d,
	keyUp			= 0x48,
	keyDown			= 0x50,

	keyPageUp		= 0x49,
	keyPageDown		= 0x51,
	keyHome			= 0x47,
	keyEnd			= 0x4f,
	keyInsert		= 0x52,
	keyDelete		= 0x53,
	keyEnter		= 0x1c,
	keyGPlus		= 0x4e,
	keyGMinus		= 0x4a,

	keyF1			= 0x3b,
	keyF2			= 0x3c,
	keyF3			= 0x3d,
	keyF4			= 0x3e,
	keyF5			= 0x3f,
	keyF6			= 0x40,
	keyF7			= 0x41,
	keyF8			= 0x42,
	keyF9			= 0x43,
	keyF10			= 0x44,
	keyF11			= 0x57,
	keyF12			= 0x58,

	keyTab			= 0x0f,

	keyA			= 0x1e,
	keyB			= 0x30,
	keyC			= 0x2e,
	keyD			= 0x20,
	keyE			= 0x12,
	keyF			= 0x21,
	keyG			= 0x22,
	keyH			= 0x23,
	keyI			= 0x17,
	keyJ			= 0x24,
	keyK			= 0x25,
	keyL			= 0x26,
	keyM			= 0x32,
	keyO			= 0x18,
	keyQ			= 0x10,
	keyR			= 0x13,
	keyS			= 0x1f,
	keyT			= 0x14,
	keyU			= 0x16,
	keyW			= 0x11,
	keyX			= 0x2d,
	keyY			= 0x15,
	keyZ			= 0x2c,

};


