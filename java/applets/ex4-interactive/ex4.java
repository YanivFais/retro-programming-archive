import java.awt.*;
import java.awt.image.*;
import java.applet.*;
import java.awt.event.*;

/**
 * This class reads PARAM tags from its HTML host page and sets
 * the color and label properties of the applet. Program execution
 * begins with the init() method. 
 */
public class ex4 extends Applet implements MouseListener,MouseMotionListener
{
	/**
	 * The entry point for the applet. 
	 */
	public void init()
	{
		initForm();
        addMouseListener(this);
        addMouseMotionListener(this);
		usePageParams();

		picture = getImage(getCodeBase(),"sky.jpg");
		font = new Font("TimesRoman",Font.ITALIC,36);
		sound = getAudioClip(getCodeBase(),"yea.au");
		TL = new Point(100,120);
    	BR = new Point(200,220);
	}

	private	final String backgroundParam = "background";
	private	final String foregroundParam = "foreground";
	private final String labelParam = "label";
	private String text;

	private int clicksCount = 0;
	private Image picture;
    private Font font;
	private AudioClip sound;
	private Point TL,BR;
	private boolean playing = false;
	
	public void mousePressed(MouseEvent e)	{ }
	public void mouseReleased(MouseEvent e)	{ }
	public void mouseEntered(MouseEvent e)	{ }
	public void mouseExited(MouseEvent e) {	}
	
	public void mouseDragged(MouseEvent e) { }
	
	public void mouseMoved(MouseEvent e) 
	{
		if (clicksCount==2)
		{
			int x = e.getX();
			int y = e.getY();
			if (x>TL.x && x<BR.x && y>TL.y && y<BR.y)
			{
				if (!playing) 
				  sound.play();
				playing = true;
			}
			else if (playing)
			{
				sound.stop();
				playing = false;
			}				
		}
	}

	public void mouseClicked(MouseEvent e)
	{
  	    clicksCount = (clicksCount+1)%3;
		repaint();
	}
	
	public void paint(Graphics screen)
	{
		screen.setFont(font);
		switch (clicksCount)
		{
		case 0:
       		screen.drawString("click mouse for some action!",10,50);
			break;
		case 1:
       		screen.drawString("click mouse for some action!",10,50);
			screen.drawString(text,10,100);
			break;
		case 2:
       		screen.drawString("click mouse for some action!",10,50);
    		screen.drawString("move mouse over image!       ",10,90);
			screen.drawImage(picture,TL.x,TL.y,BR.x-TL.x,BR.y-TL.y,this);
			break;
		}
	}
	
	
	public void start() 
	{
		clicksCount = 0;
	}
	public void stop() 
	{
		clicksCount = 0;
	}
	
	/**
	 * Reads parameters from the applet's HTML host and sets applet
	 * properties.
	 */
	private void usePageParams()
	{
		final String defaultLabel = "long live the queen!";
		final String defaultBackground = "C0C0C0";
		final String defaultForeground = "000000";
		String backgroundValue;
		String foregroundValue;

		/** 
		 * Read the <PARAM NAME="label" VALUE="some string">,
		 * <PARAM NAME="background" VALUE="rrggbb">,
		 * and <PARAM NAME="foreground" VALUE="rrggbb"> tags from
		 * the applet's HTML host.
		 */
		text = getParameter(labelParam);
		backgroundValue = getParameter(backgroundParam);
		foregroundValue = getParameter(foregroundParam);

		if ((text == null) || (backgroundValue == null) ||
			(foregroundValue == null))
		{
			/**
			 * There was something wrong with the HTML host tags.
			 * Generate default values.
			 */
			text =  defaultLabel;
			backgroundValue = defaultBackground;
			foregroundValue = defaultForeground;
		}

		/**
		 * Set the applet's string label, background color, and
		 * foreground colors.
		 */
		this.setBackground(stringToColor(backgroundValue));
		this.setForeground(stringToColor(foregroundValue));
	}

	/**
	 * Converts a string formatted as "rrggbb" to an awt.Color object
	 */
	private Color stringToColor(String paramValue)
	{
		int red;
		int green;
		int blue;

		red = (Integer.decode("0x" + paramValue.substring(0,2))).intValue();
		green = (Integer.decode("0x" + paramValue.substring(2,4))).intValue();
		blue = (Integer.decode("0x" + paramValue.substring(4,6))).intValue();

		return new Color(red,green,blue);
	}

	/**
	 * Intializes values for the applet and its components
	 */
	void initForm()
	{
		this.setBackground(Color.red);
		this.setForeground(Color.white);
	}
}
