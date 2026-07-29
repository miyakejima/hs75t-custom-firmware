using System.Linq;

namespace Hs75tTool.Core;

public sealed record PayloadAction(PayloadActionKind Kind, int Offset, int Length, byte[] Raw, int? KeyCode = null, int? Milliseconds = null, int? MinMilliseconds = null, int? MaxMilliseconds = null, int? MouseButton = null, int? DeltaX = null, int? DeltaY = null, int? Wheel = null, int? Pan = null, byte? UnknownOpcode = null)
{
	public string DisplayName
	{
		get
		{
			PayloadActionKind kind = Kind;
			if (1 == 0)
			{
			}
			string result = kind switch
			{
				PayloadActionKind.Tap => "Tap", 
				PayloadActionKind.KeyDown => "Down", 
				PayloadActionKind.KeyUp => "Up", 
				PayloadActionKind.FixedDelay => "Delay", 
				PayloadActionKind.RandomDelay => "Random", 
				PayloadActionKind.MouseButtonDown => "Mouse Down", 
				PayloadActionKind.MouseButtonUp => "Mouse Up", 
				PayloadActionKind.MouseMove => "Mouse Move", 
				PayloadActionKind.MouseWheel => "Mouse Wheel", 
				PayloadActionKind.ExtendedTap => "Ext Tap", 
				PayloadActionKind.ExtendedKeyDown => "Ext Down", 
				PayloadActionKind.ExtendedKeyUp => "Ext Up", 
				_ => "Unknown", 
			};
			if (1 == 0)
			{
			}
			return result;
		}
	}

	public string Detail
	{
		get
		{
			PayloadActionKind kind = Kind;
			if (1 == 0)
			{
			}
			string result;
			switch (kind)
			{
			case PayloadActionKind.Tap:
			case PayloadActionKind.KeyDown:
			case PayloadActionKind.KeyUp:
				result = KeyCodeMap.NameFor(KeyCode.GetValueOrDefault());
				break;
			case PayloadActionKind.ExtendedTap:
			case PayloadActionKind.ExtendedKeyDown:
			case PayloadActionKind.ExtendedKeyUp:
				result = $"KC {KeyCode}";
				break;
			case PayloadActionKind.FixedDelay:
				result = $"{Milliseconds} ms";
				break;
			case PayloadActionKind.RandomDelay:
				result = $"{MinMilliseconds}-{MaxMilliseconds} ms";
				break;
			case PayloadActionKind.MouseButtonDown:
			case PayloadActionKind.MouseButtonUp:
				result = MouseButtonName(MouseButton.GetValueOrDefault());
				break;
			case PayloadActionKind.MouseMove:
				result = $"X {DeltaX}, Y {DeltaY}";
				break;
			case PayloadActionKind.MouseWheel:
				result = $"Wheel {Wheel}, Pan {Pan}";
				break;
			case PayloadActionKind.UnknownRaw:
				result = PayloadCodec.BytesToHex(Raw);
				break;
			default:
				result = string.Empty;
				break;
			}
			if (1 == 0)
			{
			}
			return result;
		}
	}

	public bool IsDelay
	{
		get
		{
			PayloadActionKind kind = Kind;
			if ((uint)(kind - 3) <= 1u)
			{
				return true;
			}
			return false;
		}
	}

	public bool IsMouse
	{
		get
		{
			PayloadActionKind kind = Kind;
			if ((uint)(kind - 5) <= 3u)
			{
				return true;
			}
			return false;
		}
	}

	public PayloadAction CloneForEdit()
	{
		return this with
		{
			Raw = Raw.ToArray()
		};
	}

	public static string MouseButtonName(int button)
	{
		if (1 == 0)
		{
		}
		string result;
		switch (button)
		{
		case 1:
			result = "Left";
			break;
		case 2:
			result = "Right";
			break;
		case 3:
			result = "Middle";
			break;
		case 4:
			result = "X1";
			break;
		case 5:
			result = "X2";
			break;
		case 6:
		case 7:
		case 8:
			result = $"Button {button}";
			break;
		default:
			result = $"Button {button}";
			break;
		}
		if (1 == 0)
		{
		}
		return result;
	}
}
