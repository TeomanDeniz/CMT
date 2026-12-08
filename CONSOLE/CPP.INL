#ifndef CONSOLE_HPP
#error "ERROR - PLEASE DON'T USE THIS LIBRARY DIRECTLY!!!"
#endif /* !CONSOLE_HPP */

#ifndef SEAL_CMT_CONSOLE_CPP
#define SEAL_CMT_CONSOLE_CPP

/* **************************** [v] INCLUDES [v] **************************** */
#include <new>
/******* """""
 * void	*operator new(...);
 */
/* **************************** [^] INCLUDES [^] **************************** */

/* ************************** [v] EVENT TYPES [v] *************************** */
typedef void	(*T_CMT_CONSOLE_ON_SIZE)(unsigned int, unsigned int);
typedef void	(*T_CMT_CONSOLE_ON_PLACE)(int, int);
typedef void	(*T_CMT_CONSOLE_ON_SIGNAL)(void);
typedef void	(*T_CMT_CONSOLE_ON_KEY)(unsigned int);
typedef void	(*T_CMT_CONSOLE_ON_MOUSE)(
	unsigned int,
	unsigned int,
	unsigned int
);
/* ************************** [^] EVENT TYPES [^] *************************** */

/******************************************************************************\
|* EVERY MEMBER CALLS ITS C FUNCTION (CONSOLE_KEY, IN "C.INL") WITH THE C     *|
|* STATE THE OBJECT KEEPS INSIDE IT. THE lower CASE MEMBERS ONLY CALL THE     *|
|* UPPER CASE ONES, AND THE VALUES ARE REFERENCES TO THE FIELDS OF THE C      *|
|* STATE, SO THE C FUNCTIONS AND THE OBJECT ALWAYS SEE THE SAME DATA. THE     *|
|* BODIES ARE IN "CPP/", ONE FILE PER MEMBER, LIKE "C/" AND "C_OOP/".         *|
\******************************************************************************/
namespace cmt
{
	class CONSOLE
	{
	private:
		/* THE C API STATE: THE BYTES ONLY GET THE STRICTEST ALIGNMENT */
		union U_STATE
		{
			unsigned char	BYTES[sizeof(struct S_CONSOLE)];
			long double		ALIGN_FLOAT;
			long			ALIGN_INTEGER;
			void			*ALIGN_POINTER;
			void			(*ALIGN_FUNCTION)(void);
		}	CMT__VALUE__STATE;

	public:
		struct S_CONSOLE	*CMT__METHOD__STATE(void)
		{
			return (reinterpret_cast<struct S_CONSOLE *>(&CMT__VALUE__STATE));
		}

		/* ****************** [v] console.put.colored [v] ******************* */
		class T_PUT_COLORED
		{
		private:
			CONSOLE	*CMT__VALUE__OWNER;

		public:
			explicit T_PUT_COLORED(CONSOLE *OWNER) :
				CMT__VALUE__OWNER(OWNER) {}

			CONSOLE	*STRING(
				const char *STRING_VALUE,
				unsigned int COLOR_VALUE,
				unsigned int X,
				unsigned int Y
			);
			CONSOLE	*string(
				const char *STRING_VALUE,
				unsigned int COLOR_VALUE,
				unsigned int X,
				unsigned int Y
			)
			{
				return (STRING(STRING_VALUE, COLOR_VALUE, X, Y));
			}

			CONSOLE	*LINE(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*line(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (
					LINE(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y
					)
				);
			}

			CONSOLE	*CURVE(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				float CURVE_START,
				float CURVE_END
			);
			CONSOLE	*curve(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				float CURVE_START,
				float CURVE_END
			)
			{
				return (
					CURVE(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y,
						CURVE_START,
						CURVE_END
					)
				);
			}

			CONSOLE	*FRAME(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*frame(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (
					FRAME(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y
					)
				);
			}

			CONSOLE	*FRAME_RADIUS(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			);
			CONSOLE	*frame_radius(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			)
			{
				return (
					FRAME_RADIUS(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y,
						RADIUS
					)
				);
			}

			CONSOLE	*RECTANGLE(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*rectangle(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (
					RECTANGLE(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y
					)
				);
			}

			CONSOLE	*RECTANGLE_RADIUS(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			);
			CONSOLE	*rectangle_radius(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			)
			{
				return (
					RECTANGLE_RADIUS(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y,
						RADIUS
					)
				);
			}

			CONSOLE	*CIRCLE(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*circle(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (
					CIRCLE(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y
					)
				);
			}

			CONSOLE	*ELLIPSE(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*ellipse(
				char CHARACTER,
				unsigned int COLOR_VALUE,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (
					ELLIPSE(
						CHARACTER,
						COLOR_VALUE,
						START_X,
						START_Y,
						END_X,
						END_Y
					)
				);
			}
		};

		/* ********************** [v] console.put [v] *********************** */
		class T_PUT
		{
		private:
			CONSOLE	*CMT__VALUE__OWNER;

		public:
			explicit T_PUT(CONSOLE *OWNER) :
				CMT__VALUE__OWNER(OWNER),
				COLORED(OWNER),
				colored(COLORED) {}

			CONSOLE	*STRING(
				const char *STRING_VALUE,
				unsigned int X,
				unsigned int Y
			);
			CONSOLE	*string(
				const char *STRING_VALUE,
				unsigned int X,
				unsigned int Y
			)
			{
				return (STRING(STRING_VALUE, X, Y));
			}

			CONSOLE	*LINE(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*line(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (LINE(CHARACTER, START_X, START_Y, END_X, END_Y));
			}

			CONSOLE	*CURVE(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				float CURVE_START,
				float CURVE_END
			);
			CONSOLE	*curve(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				float CURVE_START,
				float CURVE_END
			)
			{
				return (
					CURVE(
						CHARACTER,
						START_X,
						START_Y,
						END_X,
						END_Y,
						CURVE_START,
						CURVE_END
					)
				);
			}

			CONSOLE	*FRAME(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*frame(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (FRAME(CHARACTER, START_X, START_Y, END_X, END_Y));
			}

			CONSOLE	*FRAME_RADIUS(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			);
			CONSOLE	*frame_radius(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			)
			{
				return (
					FRAME_RADIUS(
						CHARACTER,
						START_X,
						START_Y,
						END_X,
						END_Y,
						RADIUS
					)
				);
			}

			CONSOLE	*RECTANGLE(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*rectangle(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (RECTANGLE(CHARACTER, START_X, START_Y, END_X, END_Y));
			}

			CONSOLE	*RECTANGLE_RADIUS(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			);
			CONSOLE	*rectangle_radius(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y,
				unsigned int RADIUS
			)
			{
				return (
					RECTANGLE_RADIUS(
						CHARACTER,
						START_X,
						START_Y,
						END_X,
						END_Y,
						RADIUS
					)
				);
			}

			CONSOLE	*CIRCLE(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*circle(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (CIRCLE(CHARACTER, START_X, START_Y, END_X, END_Y));
			}

			CONSOLE	*ELLIPSE(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			CONSOLE	*ellipse(
				char CHARACTER,
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (ELLIPSE(CHARACTER, START_X, START_Y, END_X, END_Y));
			}

			T_PUT_COLORED	COLORED;
			T_PUT_COLORED	&colored;
		};

		/* ********************* [v] console.cursor [v] ********************* */
		class T_CURSOR
		{
		private:
			CONSOLE	*CMT__VALUE__OWNER;

		public:
			explicit T_CURSOR(CONSOLE *OWNER) :
				CMT__VALUE__OWNER(OWNER) {}

			CONSOLE	*COLOR(unsigned int COLOR_VALUE);
			CONSOLE	*color(unsigned int COLOR_VALUE)
			{
				return (COLOR(COLOR_VALUE));
			}

			CONSOLE	*DEFAULT_COLOR(void);
			CONSOLE	*default_color(void)
			{
				return (DEFAULT_COLOR());
			}

			CONSOLE	*X(unsigned int X_VALUE);
			CONSOLE	*x(unsigned int X_VALUE)
			{
				return (X(X_VALUE));
			}

			CONSOLE	*Y(unsigned int Y_VALUE);
			CONSOLE	*y(unsigned int Y_VALUE)
			{
				return (Y(Y_VALUE));
			}

			CONSOLE	*XY(unsigned int X_VALUE, unsigned int Y_VALUE);
			CONSOLE	*xy(unsigned int X_VALUE, unsigned int Y_VALUE)
			{
				return (XY(X_VALUE, Y_VALUE));
			}

			CONSOLE	*MOVE_X(int X_VALUE);
			CONSOLE	*move_x(int X_VALUE)
			{
				return (MOVE_X(X_VALUE));
			}

			CONSOLE	*MOVE_Y(int Y_VALUE);
			CONSOLE	*move_y(int Y_VALUE)
			{
				return (MOVE_Y(Y_VALUE));
			}

			CONSOLE	*MOVE_XY(int X_VALUE, int Y_VALUE);
			CONSOLE	*move_xy(int X_VALUE, int Y_VALUE)
			{
				return (MOVE_XY(X_VALUE, Y_VALUE));
			}

			CONSOLE	*SHOW(BOOLEAN STATE);
			CONSOLE	*show(BOOLEAN STATE)
			{
				return (SHOW(STATE));
			}

			CONSOLE	*SIZE(unsigned long SIZE_VALUE);
			CONSOLE	*size(unsigned long SIZE_VALUE)
			{
				return (SIZE(SIZE_VALUE));
			}
		};

		/* ********************* [v] console.event [v] ********************** */
		class T_EVENT
		{
		public:
			explicit T_EVENT(struct S_CONSOLE *STATE) :
				ON_RESIZE(STATE->EVENT.ON_RESIZE),
				on_resize(STATE->EVENT.ON_RESIZE),
				ON_MOVE(STATE->EVENT.ON_MOVE),
				on_move(STATE->EVENT.ON_MOVE),
				ON_CLOSE(STATE->EVENT.ON_CLOSE),
				on_close(STATE->EVENT.ON_CLOSE),
				ON_FOCUS(STATE->EVENT.ON_FOCUS),
				on_focus(STATE->EVENT.ON_FOCUS),
				ON_BLUR(STATE->EVENT.ON_BLUR),
				on_blur(STATE->EVENT.ON_BLUR),
				ON_KEY(STATE->EVENT.ON_KEY),
				on_key(STATE->EVENT.ON_KEY),
				ON_MOUSE(STATE->EVENT.ON_MOUSE),
				on_mouse(STATE->EVENT.ON_MOUSE) {}

			T_CMT_CONSOLE_ON_SIZE	&ON_RESIZE;
			T_CMT_CONSOLE_ON_SIZE	&on_resize;
			T_CMT_CONSOLE_ON_PLACE	&ON_MOVE;
			T_CMT_CONSOLE_ON_PLACE	&on_move;
			T_CMT_CONSOLE_ON_SIGNAL	&ON_CLOSE;
			T_CMT_CONSOLE_ON_SIGNAL	&on_close;
			T_CMT_CONSOLE_ON_SIGNAL	&ON_FOCUS;
			T_CMT_CONSOLE_ON_SIGNAL	&on_focus;
			T_CMT_CONSOLE_ON_SIGNAL	&ON_BLUR;
			T_CMT_CONSOLE_ON_SIGNAL	&on_blur;
			T_CMT_CONSOLE_ON_KEY	&ON_KEY;
			T_CMT_CONSOLE_ON_KEY	&on_key;
			T_CMT_CONSOLE_ON_MOUSE	&ON_MOUSE;
			T_CMT_CONSOLE_ON_MOUSE	&on_mouse;
		};

		/* ******************* [v] console.input.wait [v] ******************* */
		class T_INPUT_WAIT
		{
		private:
			CONSOLE	*CMT__VALUE__OWNER;

		public:
			explicit T_INPUT_WAIT(CONSOLE *OWNER) :
				CMT__VALUE__OWNER(OWNER) {}

			CONSOLE	*ANY(void);
			CONSOLE	*any(void)
			{
				return (ANY());
			}

			CONSOLE	*KEY(void);
			CONSOLE	*key(void)
			{
				return (KEY());
			}

			CONSOLE	*MOUSE(void);
			CONSOLE	*mouse(void)
			{
				return (MOUSE());
			}

			CONSOLE	*MOUSE_ACTION(void);
			CONSOLE	*mouse_action(void)
			{
				return (MOUSE_ACTION());
			}

			CONSOLE	*MOUSE_MOVE(void);
			CONSOLE	*mouse_move(void)
			{
				return (MOUSE_MOVE());
			}
		};

		/* ******************* [v] console.input.get [v] ******************** */
		class T_INPUT_GET
		{
		public:
			explicit T_INPUT_GET(struct S_CONSOLE *STATE) :
				KEY(STATE->INPUT.GET.KEY),
				key(STATE->INPUT.GET.KEY),
				MOUSE(STATE->INPUT.GET.MOUSE),
				mouse(STATE->INPUT.GET.MOUSE),
				MOUSE_X(STATE->INPUT.GET.MOUSE_X),
				mouse_x(STATE->INPUT.GET.MOUSE_X),
				MOUSE_Y(STATE->INPUT.GET.MOUSE_Y),
				mouse_y(STATE->INPUT.GET.MOUSE_Y) {}

			const unsigned int	&KEY;
			const unsigned int	&key;
			const unsigned int	&MOUSE;
			const unsigned int	&mouse;
			const unsigned int	&MOUSE_X;
			const unsigned int	&mouse_x;
			const unsigned int	&MOUSE_Y;
			const unsigned int	&mouse_y;
		};

		/* ********************* [v] console.input [v] ********************** */
		class T_INPUT
		{
		public:
			explicit T_INPUT(CONSOLE *OWNER) :
				WAIT(OWNER),
				wait(WAIT),
				GET(OWNER->CMT__METHOD__STATE()),
				get(GET) {}

			T_INPUT_WAIT	WAIT;
			T_INPUT_WAIT	&wait;
			T_INPUT_GET		GET;
			T_INPUT_GET		&get;
		};

		/* ******************* [v] console.get.cursor [v] ******************* */
		class T_GET_CURSOR
		{
		public:
			explicit T_GET_CURSOR(struct S_CONSOLE *STATE) :
				SIZE(STATE->GET.CURSOR.SIZE),
				size(STATE->GET.CURSOR.SIZE),
				X(STATE->GET.CURSOR.X),
				x(STATE->GET.CURSOR.X),
				Y(STATE->GET.CURSOR.Y),
				y(STATE->GET.CURSOR.Y),
				COLOR(STATE->GET.CURSOR.COLOR),
				color(STATE->GET.CURSOR.COLOR),
				DEFAULT_COLOR(STATE->GET.CURSOR.DEFAULT_COLOR),
				default_color(STATE->GET.CURSOR.DEFAULT_COLOR),
				VISIBLE(STATE->GET.CURSOR.VISIBLE),
				visible(STATE->GET.CURSOR.VISIBLE) {}

			const unsigned long	&SIZE;
			const unsigned long	&size;
			const int			&X;
			const int			&x;
			const int			&Y;
			const int			&y;
			const unsigned int	&COLOR;
			const unsigned int	&color;
			const unsigned int	&DEFAULT_COLOR;
			const unsigned int	&default_color;
			const BOOLEAN		&VISIBLE;
			const BOOLEAN		&visible;
		};

		/* ********************** [v] console.get [v] *********************** */
		class T_GET
		{
		private:
			CONSOLE	*CMT__VALUE__OWNER;

		public:
			explicit T_GET(CONSOLE *OWNER) :
				CMT__VALUE__OWNER(OWNER),
				ACTIVE(OWNER->CMT__METHOD__STATE()->GET.ACTIVE),
				active(OWNER->CMT__METHOD__STATE()->GET.ACTIVE),
				TERMINAL(OWNER->CMT__METHOD__STATE()->GET.TERMINAL),
				terminal(OWNER->CMT__METHOD__STATE()->GET.TERMINAL),
				ROWS(OWNER->CMT__METHOD__STATE()->GET.ROWS),
				rows(OWNER->CMT__METHOD__STATE()->GET.ROWS),
				COLUMNS(OWNER->CMT__METHOD__STATE()->GET.COLUMNS),
				columns(OWNER->CMT__METHOD__STATE()->GET.COLUMNS),
				PIXEL_WIDTH(OWNER->CMT__METHOD__STATE()->GET.PIXEL_WIDTH),
				pixel_width(OWNER->CMT__METHOD__STATE()->GET.PIXEL_WIDTH),
				PIXEL_HEIGHT(OWNER->CMT__METHOD__STATE()->GET.PIXEL_HEIGHT),
				pixel_height(OWNER->CMT__METHOD__STATE()->GET.PIXEL_HEIGHT),
				X(OWNER->CMT__METHOD__STATE()->GET.X),
				x(OWNER->CMT__METHOD__STATE()->GET.X),
				Y(OWNER->CMT__METHOD__STATE()->GET.Y),
				y(OWNER->CMT__METHOD__STATE()->GET.Y),
				COLOR(OWNER->CMT__METHOD__STATE()->GET.COLOR),
				color(OWNER->CMT__METHOD__STATE()->GET.COLOR),
				DEFAULT_COLOR(OWNER->CMT__METHOD__STATE()->GET.DEFAULT_COLOR),
				default_color(OWNER->CMT__METHOD__STATE()->GET.DEFAULT_COLOR),
				WIDTH(OWNER->CMT__METHOD__STATE()->GET.WIDTH),
				width(OWNER->CMT__METHOD__STATE()->GET.WIDTH),
				HEIGHT(OWNER->CMT__METHOD__STATE()->GET.HEIGHT),
				height(OWNER->CMT__METHOD__STATE()->GET.HEIGHT),
				CURSOR(OWNER->CMT__METHOD__STATE()),
				cursor(CURSOR) {}

			char	*LINE(
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			char	*line(
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (LINE(START_X, START_Y, END_X, END_Y));
			}

			char	**AREA(
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			);
			char	**area(
				unsigned int START_X,
				unsigned int START_Y,
				unsigned int END_X,
				unsigned int END_Y
			)
			{
				return (AREA(START_X, START_Y, END_X, END_Y));
			}

			const BOOLEAN		&ACTIVE;
			const BOOLEAN		&active;
			const BOOLEAN		&TERMINAL;
			const BOOLEAN		&terminal;
			const unsigned int	&ROWS;
			const unsigned int	&rows;
			const unsigned int	&COLUMNS;
			const unsigned int	&columns;
			const unsigned int	&PIXEL_WIDTH;
			const unsigned int	&pixel_width;
			const unsigned int	&PIXEL_HEIGHT;
			const unsigned int	&pixel_height;
			const int			&X;
			const int			&x;
			const int			&Y;
			const int			&y;
			const unsigned int	&COLOR;
			const unsigned int	&color;
			const unsigned int	&DEFAULT_COLOR;
			const unsigned int	&default_color;
			const unsigned int	&WIDTH;
			const unsigned int	&width;
			const unsigned int	&HEIGHT;
			const unsigned int	&height;

			T_GET_CURSOR	CURSOR;
			T_GET_CURSOR	&cursor;
		};

		/* ************************ [v] console [v] ************************* */
		CONSOLE(void);
		~CONSOLE(void);

		CONSOLE	*LOG(const char *STRING_VALUE);
		CONSOLE	*log(const char *STRING_VALUE)
		{
			return (LOG(STRING_VALUE));
		}

		CONSOLE	*WARNING(const char *STRING_VALUE);
		CONSOLE	*warning(const char *STRING_VALUE)
		{
			return (WARNING(STRING_VALUE));
		}

		CONSOLE	*WARNING_AT(
			const char *STRING_VALUE,
			const char *THE_FILE_VALUE,
			unsigned int THE_LINE
		);
		CONSOLE	*warning_at(
			const char *STRING_VALUE,
			const char *THE_FILE_VALUE,
			unsigned int THE_LINE
		)
		{
			return (WARNING_AT(STRING_VALUE, THE_FILE_VALUE, THE_LINE));
		}

		CONSOLE	*ERROR(const char *STRING_VALUE);
		CONSOLE	*error(const char *STRING_VALUE)
		{
			return (ERROR(STRING_VALUE));
		}

		CONSOLE	*ERROR_AT(
			const char *STRING_VALUE,
			const char *THE_FILE_VALUE,
			unsigned int THE_LINE
		);
		CONSOLE	*error_at(
			const char *STRING_VALUE,
			const char *THE_FILE_VALUE,
			unsigned int THE_LINE
		)
		{
			return (ERROR_AT(STRING_VALUE, THE_FILE_VALUE, THE_LINE));
		}

		CONSOLE	*X(int X_VALUE);
		CONSOLE	*x(int X_VALUE)
		{
			return (X(X_VALUE));
		}

		CONSOLE	*Y(int Y_VALUE);
		CONSOLE	*y(int Y_VALUE)
		{
			return (Y(Y_VALUE));
		}

		CONSOLE	*XY(int X_VALUE, int Y_VALUE);
		CONSOLE	*xy(int X_VALUE, int Y_VALUE)
		{
			return (XY(X_VALUE, Y_VALUE));
		}

		CONSOLE	*WIDTH(unsigned int WIDTH_VALUE);
		CONSOLE	*width(unsigned int WIDTH_VALUE)
		{
			return (WIDTH(WIDTH_VALUE));
		}

		CONSOLE	*HEIGHT(unsigned int HEIGHT_VALUE);
		CONSOLE	*height(unsigned int HEIGHT_VALUE)
		{
			return (HEIGHT(HEIGHT_VALUE));
		}

		CONSOLE	*COLOR(unsigned int COLOR_VALUE);
		CONSOLE	*color(unsigned int COLOR_VALUE)
		{
			return (COLOR(COLOR_VALUE));
		}

		CONSOLE	*DEFAULT_COLOR(void);
		CONSOLE	*default_color(void)
		{
			return (DEFAULT_COLOR());
		}

		CONSOLE	*CLEAR(void);
		CONSOLE	*clear(void)
		{
			return (CLEAR());
		}

		CONSOLE	*TITLE(const char *STRING);
		CONSOLE	*title(const char *STRING)
		{
			return (TITLE(STRING));
		}

		PTR	EXPORT(void);
		PTR	export_(void)
		{
			return (EXPORT());
		}

		CONSOLE	*IMPORT(PTR DATA);
		CONSOLE	*import(PTR DATA)
		{
			return (IMPORT(DATA));
		}

		CONSOLE	*PUSH(void);
		CONSOLE	*push(void)
		{
			return (PUSH());
		}

		CONSOLE	*POP(void);
		CONSOLE	*pop(void)
		{
			return (POP());
		}

		/* VARIADIC: BOTH SPELLINGS HAND THEIR LIST TO CONSOLE_VPRINT */
		CONSOLE	*PRINT(const char *, VA_ARGS);
		CONSOLE	*print(const char *, VA_ARGS);

		T_PUT		PUT;
		T_PUT		&put;
		T_CURSOR	CURSOR;
		T_CURSOR	&cursor;
		T_EVENT		EVENT;
		T_EVENT		&event;
		T_INPUT		INPUT;
		T_INPUT		&input;
		T_GET		GET;
		T_GET		&get;

		BOOLEAN	&HIGHLIGHTER;
		BOOLEAN	&highlighter;

	private:
		CONSOLE(const CONSOLE &); /* OWNS HANDLES AND BUFFERS: NOT COPYABLE */
		CONSOLE	&operator=(const CONSOLE &);
	};

	typedef CONSOLE	console; /* cmt::console NAMES THE SAME CLASS */
}

/* THE UNION ONLY GIVES THE BYTES THE STRICTEST ALIGNMENT, WITHOUT alignas */
union	U_CMT_CONSOLE_STORAGE
{
	unsigned char	BYTES[sizeof(cmt::CONSOLE)];
	long double		ALIGN_FLOAT;
	long			ALIGN_INTEGER;
	void			*ALIGN_POINTER;
	void			(*ALIGN_FUNCTION)(void);
};

/* **************************** [v] EXTERNS [v] ***************************** */
extern union U_CMT_CONSOLE_STORAGE	CONSOLE_STORAGE;
extern cmt::CONSOLE					&CONSOLE;
extern cmt::CONSOLE					&console;
/* **************************** [^] EXTERNS [^] ***************************** */

#include "CPP/__CONSTRUCTOR__.INL"
#include "CPP/__DESTRUCTOR__.INL"
#include "CPP/LOG.INL"
#include "CPP/WARNING.INL"
#include "CPP/WARNING_AT.INL"
#include "CPP/ERROR.INL"
#include "CPP/ERROR_AT.INL"
#include "CPP/CURSOR/COLOR.INL"
#include "CPP/CURSOR/DEFAULT_COLOR.INL"
#include "CPP/PUT/STRING.INL"
#include "CPP/X.INL"
#include "CPP/Y.INL"
#include "CPP/XY.INL"
#include "CPP/WIDTH.INL"
#include "CPP/HEIGHT.INL"
#include "CPP/COLOR.INL"
#include "CPP/DEFAULT_COLOR.INL"
#include "CPP/CLEAR.INL"
#include "CPP/TITLE.INL"
#include "CPP/EXPORT.INL"
#include "CPP/IMPORT.INL"
#include "CPP/PUSH.INL"
#include "CPP/POP.INL"
#include "CPP/PRINT.INL"
#include "CPP/CURSOR/X.INL"
#include "CPP/CURSOR/Y.INL"
#include "CPP/CURSOR/XY.INL"
#include "CPP/CURSOR/MOVE_X.INL"
#include "CPP/CURSOR/MOVE_Y.INL"
#include "CPP/CURSOR/MOVE_XY.INL"
#include "CPP/CURSOR/SHOW.INL"
#include "CPP/CURSOR/SIZE.INL"
#include "CPP/PUT/LINE.INL"
#include "CPP/PUT/CURVE.INL"
#include "CPP/PUT/FRAME.INL"
#include "CPP/PUT/FRAME_RADIUS.INL"
#include "CPP/PUT/RECTANGLE.INL"
#include "CPP/PUT/RECTANGLE_RADIUS.INL"
#include "CPP/PUT/CIRCLE.INL"
#include "CPP/PUT/ELLIPSE.INL"
#include "CPP/PUT/COLORED/STRING.INL"
#include "CPP/PUT/COLORED/LINE.INL"
#include "CPP/PUT/COLORED/CURVE.INL"
#include "CPP/PUT/COLORED/FRAME.INL"
#include "CPP/PUT/COLORED/FRAME_RADIUS.INL"
#include "CPP/PUT/COLORED/RECTANGLE.INL"
#include "CPP/PUT/COLORED/RECTANGLE_RADIUS.INL"
#include "CPP/PUT/COLORED/CIRCLE.INL"
#include "CPP/PUT/COLORED/ELLIPSE.INL"
#include "CPP/INPUT/WAIT/ANY.INL"
#include "CPP/INPUT/WAIT/KEY.INL"
#include "CPP/INPUT/WAIT/MOUSE.INL"
#include "CPP/INPUT/WAIT/MOUSE_ACTION.INL"
#include "CPP/INPUT/WAIT/MOUSE_MOVE.INL"
#include "CPP/GET/LINE.INL"
#include "CPP/GET/AREA.INL"

#define LOCALCONSTRUCTOR__CONSOLE \
	new (static_cast<void *>(&CONSOLE_STORAGE)) cmt::CONSOLE();
#define LOCALDESTRUCTOR__CONSOLE \
	CONSOLE.CURSOR.DEFAULT_COLOR()->cmt::CONSOLE::~CONSOLE();

/* .,,,,. #==========================================================# .,,,,. */
/*  \\//  |                 LINKABLE MEMBER CREATION                 |  \\//  */
/*   \/   #==========================================================#   \/   */

#undef LOCALLINKER__CONSOLE_OOP
#define LOCALLINKER__CONSOLE_OOP \
	LINK_VARIABLE(CONSOLE_STORAGE)\
	union U_CMT_CONSOLE_STORAGE	CONSOLE_STORAGE = {{0}};\
	LINK_VARIABLE(CONSOLE)\
	cmt::CONSOLE	&CONSOLE = \
		*reinterpret_cast<cmt::CONSOLE *>(&CONSOLE_STORAGE);\
	LINK_VARIABLE(console)\
	cmt::CONSOLE	&console = \
		*reinterpret_cast<cmt::CONSOLE *>(&CONSOLE_STORAGE);\
	LOCALFUNCTION__CMT_CONSOLE_CPP__CONSTRUCTOR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__DESTRUCTOR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__LOG \
	LOCALFUNCTION__CMT_CONSOLE_CPP__WARNING \
	LOCALFUNCTION__CMT_CONSOLE_CPP__WARNING_AT \
	LOCALFUNCTION__CMT_CONSOLE_CPP__ERROR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__ERROR_AT \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_COLOR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_DEFAULT_COLOR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_STRING \
	LOCALFUNCTION__CMT_CONSOLE_CPP__X \
	LOCALFUNCTION__CMT_CONSOLE_CPP__Y \
	LOCALFUNCTION__CMT_CONSOLE_CPP__XY \
	LOCALFUNCTION__CMT_CONSOLE_CPP__WIDTH \
	LOCALFUNCTION__CMT_CONSOLE_CPP__HEIGHT \
	LOCALFUNCTION__CMT_CONSOLE_CPP__COLOR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__DEFAULT_COLOR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CLEAR \
	LOCALFUNCTION__CMT_CONSOLE_CPP__TITLE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__EXPORT \
	LOCALFUNCTION__CMT_CONSOLE_CPP__IMPORT \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUSH \
	LOCALFUNCTION__CMT_CONSOLE_CPP__POP \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PRINT \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_X \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_Y \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_XY \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_MOVE_X \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_MOVE_Y \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_MOVE_XY \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_SHOW \
	LOCALFUNCTION__CMT_CONSOLE_CPP__CURSOR_SIZE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_LINE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_CURVE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_FRAME \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_FRAME_RADIUS \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_RECTANGLE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_RECTANGLE_RADIUS \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_CIRCLE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_ELLIPSE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_STRING \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_LINE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_CURVE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_FRAME \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_FRAME_RADIUS \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_RECTANGLE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_RECTANGLE_RADIUS \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_CIRCLE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__PUT_COLORED_ELLIPSE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__INPUT_WAIT_ANY \
	LOCALFUNCTION__CMT_CONSOLE_CPP__INPUT_WAIT_KEY \
	LOCALFUNCTION__CMT_CONSOLE_CPP__INPUT_WAIT_MOUSE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__INPUT_WAIT_MOUSE_ACTION \
	LOCALFUNCTION__CMT_CONSOLE_CPP__INPUT_WAIT_MOUSE_MOVE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__GET_LINE \
	LOCALFUNCTION__CMT_CONSOLE_CPP__GET_AREA

/*   /\   #==========================================================#   /\   */
/*  //\\  |                 LINKABLE MEMBER CREATION                 |  //\\  */
/* '""""' #==========================================================# '""""' */
#endif /* !SEAL_CMT_CONSOLE_CPP */

/* * * * * * * * * * * /!\ AUTOMATIC EOF TREATMENT! /!\ * * * * * * * * * * * *\
 * * AT THE ALL END OF FILES, I AM ADDING A SPECIAL BYTE <0X1A> TO END THE  * *
 * *                       FILE IN DOS, CP/M SYSTEMS                        * *
 * *   "//" FOR HANDLING THE BYTE IN MODERN COMPILERS AND #define IS FOR    * *
 * *       HANDLING "//" SYNTAX WHICH IS NOT SUPPORTED ON OLD SYSTEMS       * *
\* * * * * * * * * * * * * * * * * * *  * * * * * * * * * * * * * * * * * * * */
#undef __CMT__END_OF_FILE__
#define __CMT__END_OF_FILE__ //
