using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;

namespace Hs75tTool.Core;

public static class PayloadCodec
{
	public const byte Marker = 1;

	public const byte OpTap = 1;

	public const byte OpDown = 2;

	public const byte OpUp = 3;

	public const byte OpFixedDelay = 4;

	public const byte OpExtTap = 5;

	public const byte OpExtDown = 6;

	public const byte OpExtUp = 7;

	public const byte OpRandomDelay = 8;

	public const byte OpMouseButton = 9;

	public const byte OpMouseMove = 10;

	public const byte OpMouseWheel = 11;

	public const int MaxRandomDelayMs = 65024;

	public const int MaxFixedDelayMs = 65534;

	public const int MaxMouseDelta = 127;

	public const int ImportedTapHoldMs = 35;

	public static IReadOnlyList<PayloadAction> Decode(ReadOnlySpan<byte> data)
	{
		List<PayloadAction> list = new List<PayloadAction>();
		int num = 0;
		while (num < data.Length && data[num] != 0)
		{
			if (data[num] != 1 || num + 1 >= data.Length)
			{
				list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, num, 1, new byte[1] { data[num] }));
				num++;
				continue;
			}
			byte b = data[num + 1];
			switch (b)
			{
			case 1:
			case 2:
			case 3:
				if (num + 2 >= data.Length)
				{
					int offset8 = num;
					int length4 = data.Length - num;
					ref ReadOnlySpan<byte> reference = ref data;
					int num2 = num;
					byte[] raw8 = reference.Slice(num2, reference.Length - num2).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset8, length4, raw8, null, null, null, null, null, null, null, null, null, unknownOpcode));
					num = data.Length;
				}
				else
				{
					list.Add(new PayloadAction(ToKeyKind(b), num, 3, data.Slice(num, 3).ToArray(), data[num + 2]));
					num += 3;
				}
				break;
			case 4:
				if (num + 3 >= data.Length)
				{
					int offset11 = num;
					int length6 = data.Length - num;
					ref ReadOnlySpan<byte> reference = ref data;
					int num2 = num;
					byte[] raw11 = reference.Slice(num2, reference.Length - num2).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset11, length6, raw11, null, null, null, null, null, null, null, null, null, unknownOpcode));
					num = data.Length;
				}
				else
				{
					int value3 = DecodeFixedDelay(data[num + 2], data[num + 3]);
					int offset12 = num;
					byte[] raw12 = data.Slice(num, 4).ToArray();
					int? wheel = value3;
					list.Add(new PayloadAction(PayloadActionKind.FixedDelay, offset12, 4, raw12, null, wheel));
					num += 4;
				}
				break;
			case 5:
			case 6:
			case 7:
				if (num + 3 >= data.Length)
				{
					int offset13 = num;
					int length7 = data.Length - num;
					ref ReadOnlySpan<byte> reference = ref data;
					int num2 = num;
					byte[] raw13 = reference.Slice(num2, reference.Length - num2).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset13, length7, raw13, null, null, null, null, null, null, null, null, null, unknownOpcode));
					num = data.Length;
				}
				else
				{
					int value4 = data[num + 2] | (data[num + 3] << 8);
					list.Add(new PayloadAction(ToExtendedKind(b), num, 4, data.Slice(num, 4).ToArray(), value4));
					num += 4;
				}
				break;
			case 8:
				if (num + 5 >= data.Length)
				{
					int offset9 = num;
					int length5 = data.Length - num;
					ref ReadOnlySpan<byte> reference = ref data;
					int num2 = num;
					byte[] raw9 = reference.Slice(num2, reference.Length - num2).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset9, length5, raw9, null, null, null, null, null, null, null, null, null, unknownOpcode));
					num = data.Length;
				}
				else
				{
					int value = DecodeBase255(data[num + 2], data[num + 3]);
					int value2 = DecodeBase255(data[num + 4], data[num + 5]);
					int offset10 = num;
					byte[] raw10 = data.Slice(num, 6).ToArray();
					int? wheel = value;
					int? pan = value2;
					list.Add(new PayloadAction(PayloadActionKind.RandomDelay, offset10, 6, raw10, null, null, wheel, pan));
					num += 6;
				}
				break;
			case 9:
			{
				if (num + 3 >= data.Length)
				{
					int offset14 = num;
					int length8 = data.Length - num;
					ref ReadOnlySpan<byte> reference = ref data;
					int num2 = num;
					byte[] raw14 = reference.Slice(num2, reference.Length - num2).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset14, length8, raw14, null, null, null, null, null, null, null, null, null, unknownOpcode));
					num = data.Length;
					break;
				}
				byte b2 = data[num + 2];
				byte b3 = data[num + 3];
				bool flag = ((b2 < 1 || b2 > 8) ? true : false);
				bool flag2 = flag;
				bool flag3 = flag2;
				if (!flag3)
				{
					bool flag4 = ((b3 < 1 || b3 > 2) ? true : false);
					flag3 = flag4;
				}
				if (flag3)
				{
					int offset15 = num;
					byte[] raw15 = data.Slice(num, 4).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset15, 4, raw15, null, null, null, null, null, null, null, null, null, unknownOpcode));
				}
				else
				{
					int kind = ((b3 == 1) ? 5 : 6);
					int offset16 = num;
					byte[] raw16 = data.Slice(num, 4).ToArray();
					int? pan = b2;
					list.Add(new PayloadAction((PayloadActionKind)kind, offset16, 4, raw16, null, null, null, null, pan));
				}
				num += 4;
				break;
			}
			case 10:
				if (num + 3 >= data.Length)
				{
					int offset5 = num;
					int length3 = data.Length - num;
					ref ReadOnlySpan<byte> reference = ref data;
					int num2 = num;
					byte[] raw5 = reference.Slice(num2, reference.Length - num2).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset5, length3, raw5, null, null, null, null, null, null, null, null, null, unknownOpcode));
					num = data.Length;
					break;
				}
				if (data[num + 2] == 0 || data[num + 3] == 0)
				{
					int offset6 = num;
					byte[] raw6 = data.Slice(num, 4).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset6, 4, raw6, null, null, null, null, null, null, null, null, null, unknownOpcode));
				}
				else
				{
					int offset7 = num;
					byte[] raw7 = data.Slice(num, 4).ToArray();
					int? pan = DecodeMouseSigned(data[num + 2]);
					int? wheel = DecodeMouseSigned(data[num + 3]);
					list.Add(new PayloadAction(PayloadActionKind.MouseMove, offset7, 4, raw7, null, null, null, null, null, pan, wheel));
				}
				num += 4;
				break;
			case 11:
				if (num + 3 >= data.Length)
				{
					int offset2 = num;
					int length2 = data.Length - num;
					ref ReadOnlySpan<byte> reference = ref data;
					int num2 = num;
					byte[] raw2 = reference.Slice(num2, reference.Length - num2).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset2, length2, raw2, null, null, null, null, null, null, null, null, null, unknownOpcode));
					num = data.Length;
					break;
				}
				if (data[num + 2] == 0 || data[num + 3] == 0)
				{
					int offset3 = num;
					byte[] raw3 = data.Slice(num, 4).ToArray();
					byte? unknownOpcode = b;
					list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset3, 4, raw3, null, null, null, null, null, null, null, null, null, unknownOpcode));
				}
				else
				{
					int offset4 = num;
					byte[] raw4 = data.Slice(num, 4).ToArray();
					int? wheel = DecodeMouseSigned(data[num + 2]);
					int? pan = DecodeMouseSigned(data[num + 3]);
					list.Add(new PayloadAction(PayloadActionKind.MouseWheel, offset4, 4, raw4, null, null, null, null, null, null, null, wheel, pan));
				}
				num += 4;
				break;
			default:
			{
				int offset = num;
				int length = Math.Min(2, data.Length - num);
				byte[] raw = data.Slice(num, Math.Min(2, data.Length - num)).ToArray();
				byte? unknownOpcode = b;
				list.Add(new PayloadAction(PayloadActionKind.UnknownRaw, offset, length, raw, null, null, null, null, null, null, null, null, null, unknownOpcode));
				num += 2;
				break;
			}
			}
		}
		return list;
	}

	public static byte[] Encode(IEnumerable<PayloadAction> actions)
	{
		List<byte> list = new List<byte>();
		foreach (PayloadAction action in actions)
		{
			list.AddRange(EncodeAction(action));
		}
		return list.ToArray();
	}

	public static byte[] EncodeAction(PayloadAction action)
	{
		PayloadActionKind kind = action.Kind;
		if (1 == 0)
		{
		}
		byte[] result = kind switch
		{
			PayloadActionKind.Tap => new byte[3]
			{
				1,
				1,
				CheckedByte(action.KeyCode, "key")
			}, 
			PayloadActionKind.KeyDown => new byte[3]
			{
				1,
				2,
				CheckedByte(action.KeyCode, "key")
			}, 
			PayloadActionKind.KeyUp => new byte[3]
			{
				1,
				3,
				CheckedByte(action.KeyCode, "key")
			}, 
			PayloadActionKind.FixedDelay => EncodeFixedDelay(action.Milliseconds.GetValueOrDefault()), 
			PayloadActionKind.RandomDelay => EncodeRandomDelay(action.MinMilliseconds.GetValueOrDefault(), action.MaxMilliseconds.GetValueOrDefault()), 
			PayloadActionKind.MouseButtonDown => EncodeMouseButton(action.MouseButton.GetValueOrDefault(), down: true), 
			PayloadActionKind.MouseButtonUp => EncodeMouseButton(action.MouseButton.GetValueOrDefault(), down: false), 
			PayloadActionKind.MouseMove => EncodeMouseMove(action.DeltaX.GetValueOrDefault(), action.DeltaY.GetValueOrDefault()), 
			PayloadActionKind.MouseWheel => EncodeMouseWheel(action.Wheel.GetValueOrDefault(), action.Pan.GetValueOrDefault()), 
			PayloadActionKind.ExtendedTap => EncodeExtended(5, action.KeyCode.GetValueOrDefault()), 
			PayloadActionKind.ExtendedKeyDown => EncodeExtended(6, action.KeyCode.GetValueOrDefault()), 
			PayloadActionKind.ExtendedKeyUp => EncodeExtended(7, action.KeyCode.GetValueOrDefault()), 
			PayloadActionKind.UnknownRaw => action.Raw.ToArray(), 
			_ => throw new PayloadCodecException($"Unsupported payload action: {action.Kind}"), 
		};
		if (1 == 0)
		{
		}
		return result;
	}

	public static byte[] EncodeFixedDelay(int milliseconds)
	{
		int num = ClampChecked(milliseconds, 0, 65534, "fixed delay");
		return new byte[4]
		{
			1,
			4,
			(byte)((num & 0xFF) + 1),
			(byte)(((num >> 8) & 0xFF) + 1)
		};
	}

	public static int DecodeFixedDelay(byte lo, byte hi)
	{
		if (lo == 0 || hi == 0)
		{
			throw new PayloadCodecException("Fixed delay bytes must be nonzero.");
		}
		return (lo - 1) | (hi - 1 << 8);
	}

	public static byte[] EncodeRandomDelay(int minMilliseconds, int maxMilliseconds)
	{
		int num = ClampChecked(minMilliseconds, 0, 65024, "random min");
		int num2 = ClampChecked(maxMilliseconds, 0, 65024, "random max");
		if (num2 < num)
		{
			throw new PayloadCodecException("Random max must be greater than or equal to min.");
		}
		var (b, b2) = EncodeBase255(num);
		var (b3, b4) = EncodeBase255(num2);
		return new byte[6] { 1, 8, b, b2, b3, b4 };
	}

	public static (byte Lo, byte Hi) EncodeBase255(int milliseconds)
	{
		int num = ClampChecked(milliseconds, 0, 65024, "random delay bound");
		return (Lo: (byte)(num % 255 + 1), Hi: (byte)(num / 255 + 1));
	}

	public static int DecodeBase255(byte lo, byte hi)
	{
		if (lo == 0 || hi == 0)
		{
			throw new PayloadCodecException("Random delay bound bytes must be nonzero.");
		}
		return lo - 1 + (hi - 1) * 255;
	}

	public static byte[] EncodeMouseButton(int button, bool down)
	{
		int num = ClampChecked(button, 1, 8, "mouse button");
		return new byte[4]
		{
			1,
			9,
			(byte)num,
			(byte)(down ? 1u : 2u)
		};
	}

	public static byte[] EncodeMouseMove(int dx, int dy)
	{
		return new byte[4]
		{
			1,
			10,
			EncodeMouseSigned(dx),
			EncodeMouseSigned(dy)
		};
	}

	public static byte[] EncodeMouseWheel(int wheel, int pan)
	{
		return new byte[4]
		{
			1,
			11,
			EncodeMouseSigned(wheel),
			EncodeMouseSigned(pan)
		};
	}

	public static byte EncodeMouseSigned(int value)
	{
		int num = ClampChecked(value, -127, 127, "mouse signed value");
		return (byte)(num + 128);
	}

	public static int DecodeMouseSigned(byte value)
	{
		if (value == 0)
		{
			throw new PayloadCodecException("Mouse signed payload bytes must be nonzero.");
		}
		return value - 128;
	}

	public static IReadOnlyList<PayloadAction> SplitMouseMove(int dx, int dy)
	{
		List<PayloadAction> list = new List<PayloadAction>();
		int num = dx;
		int num2 = dy;
		while (num != 0 || num2 != 0)
		{
			int num3 = Math.Clamp(num, -127, 127);
			int num4 = Math.Clamp(num2, -127, 127);
			byte[] array = EncodeMouseMove(num3, num4);
			int length = array.Length;
			int? deltaX = num3;
			int? deltaY = num4;
			list.Add(new PayloadAction(PayloadActionKind.MouseMove, 0, length, array, null, null, null, null, null, deltaX, deltaY));
			num -= num3;
			num2 -= num4;
		}
		if (list.Count == 0)
		{
			byte[] array2 = EncodeMouseMove(0, 0);
			int length2 = array2.Length;
			int? deltaY = 0;
			int? deltaX = 0;
			list.Add(new PayloadAction(PayloadActionKind.MouseMove, 0, length2, array2, null, null, null, null, null, deltaY, deltaX));
		}
		return list;
	}

	public static string BytesToHex(IEnumerable<byte> bytes)
	{
		return string.Join(" ", bytes.Select((byte value) => value.ToString("x2", CultureInfo.InvariantCulture)));
	}

	public static byte[] ParseHex(string text)
	{
		string text2 = text.Replace("0x", string.Empty, StringComparison.OrdinalIgnoreCase).Replace(",", " ", StringComparison.Ordinal).Replace(";", " ", StringComparison.Ordinal)
			.Trim();
		if (text2.Length == 0)
		{
			return Array.Empty<byte>();
		}
		string[] parts = text2.Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries);
		if (parts.Length == 1 && parts[0].Length > 2)
		{
			if (parts[0].Length % 2 != 0)
			{
				throw new PayloadCodecException("Hex strings must have an even number of digits.");
			}
			parts = (from index in Enumerable.Range(0, parts[0].Length / 2)
				select parts[0].Substring(index * 2, 2)).ToArray();
		}
		byte[] array = new byte[parts.Length];
		for (int num = 0; num < parts.Length; num++)
		{
			if (!byte.TryParse(parts[num], NumberStyles.HexNumber, CultureInfo.InvariantCulture, out array[num]))
			{
				throw new PayloadCodecException("Invalid byte: " + parts[num]);
			}
		}
		return array;
	}

	public static IReadOnlyList<string> Validate(IEnumerable<PayloadAction> actions)
	{
		List<string> list = new List<string>();
		int num = 0;
		PayloadAction[] actionArray = actions.ToArray();
		foreach (PayloadAction action in actionArray)
		{
			try
			{
				PayloadActionKind kind = action.Kind;
				if ((kind == PayloadActionKind.Tap || kind == PayloadActionKind.ExtendedTap) ? true : false)
				{
					list.Add("Tap actions are unsafe on this keyboard path. Use explicit keyDown + fixedDelay + keyUp.");
				}
				kind = action.Kind;
				if ((uint)(kind - 10) <= 1u)
				{
					list.Add("Extended key actions are not verified for Hs75t onboard payload playback.");
				}
				if (action.Kind == PayloadActionKind.MouseMove && (Math.Abs(action.DeltaX.GetValueOrDefault()) > 127 || Math.Abs(action.DeltaY.GetValueOrDefault()) > 127))
				{
					list.Add("Mouse move chunks must be between -127 and 127. Split larger movement into multiple rows.");
				}
				if (action.Kind == PayloadActionKind.MouseWheel && (Math.Abs(action.Wheel.GetValueOrDefault()) > 127 || Math.Abs(action.Pan.GetValueOrDefault()) > 127))
				{
					list.Add("Mouse wheel/pan chunks must be between -127 and 127.");
				}
				num += EncodeAction(action).Length;
			}
			catch (Exception ex)
			{
				list.Add(ex.Message);
			}
			if (action.Kind == PayloadActionKind.UnknownRaw)
			{
				list.Add($"Unknown raw opcode at offset {action.Offset}; it will be preserved but not editable.");
			}
		}
		if (num > 65535)
		{
			list.Add("Payload data is too large.");
		}
		list.AddRange(ValidateBalancedPresses(actionArray));
		return list;
	}

	private static IEnumerable<string> ValidateBalancedPresses(IReadOnlyList<PayloadAction> actions)
	{
		Dictionary<int, int> keysDown = new Dictionary<int, int>();
		Dictionary<int, int> mouseButtonsDown = new Dictionary<int, int>();
		List<string> warnings = new List<string>();

		for (int index = 0; index < actions.Count; index++)
		{
			PayloadAction action = actions[index];
			int row = index + 1;
			switch (action.Kind)
			{
			case PayloadActionKind.KeyDown:
				if (action.KeyCode.HasValue)
				{
					int key = action.KeyCode.Value;
					if (keysDown.TryGetValue(key, out int firstRow))
					{
						warnings.Add($"{KeyCodeMap.NameFor(key)} is pressed down again at row {row} before being released from row {firstRow}.");
					}
					else
					{
						keysDown[key] = row;
					}
				}
				break;
			case PayloadActionKind.KeyUp:
				if (action.KeyCode.HasValue)
				{
					int key = action.KeyCode.Value;
					if (!keysDown.Remove(key))
					{
						warnings.Add($"{KeyCodeMap.NameFor(key)} has an up event at row {row} without a matching down event.");
					}
				}
				break;
			case PayloadActionKind.MouseButtonDown:
				if (action.MouseButton.HasValue)
				{
					int button = action.MouseButton.Value;
					if (mouseButtonsDown.TryGetValue(button, out int firstRow))
					{
						warnings.Add($"Mouse {PayloadAction.MouseButtonName(button)} is pressed down again at row {row} before being released from row {firstRow}.");
					}
					else
					{
						mouseButtonsDown[button] = row;
					}
				}
				break;
			case PayloadActionKind.MouseButtonUp:
				if (action.MouseButton.HasValue)
				{
					int button = action.MouseButton.Value;
					if (!mouseButtonsDown.Remove(button))
					{
						warnings.Add($"Mouse {PayloadAction.MouseButtonName(button)} has an up event at row {row} without a matching down event.");
					}
				}
				break;
			}
		}

		foreach (KeyValuePair<int, int> item in keysDown)
		{
			warnings.Add($"{KeyCodeMap.NameFor(item.Key)} is still down at the end of the payload (pressed at row {item.Value}).");
		}
		foreach (KeyValuePair<int, int> item in mouseButtonsDown)
		{
			warnings.Add($"Mouse {PayloadAction.MouseButtonName(item.Key)} is still down at the end of the payload (pressed at row {item.Value}).");
		}

		return warnings;
	}

	private static byte[] EncodeExtended(byte op, int keyCode)
	{
		int num = ClampChecked(keyCode, 0, 65535, "extended key");
		return new byte[4]
		{
			1,
			op,
			(byte)(num & 0xFF),
			(byte)((num >> 8) & 0xFF)
		};
	}

	private static PayloadActionKind ToKeyKind(byte op)
	{
		if (1 == 0)
		{
		}
		PayloadActionKind result = op switch
		{
			1 => PayloadActionKind.Tap, 
			2 => PayloadActionKind.KeyDown, 
			3 => PayloadActionKind.KeyUp, 
			_ => PayloadActionKind.UnknownRaw, 
		};
		if (1 == 0)
		{
		}
		return result;
	}

	private static PayloadActionKind ToExtendedKind(byte op)
	{
		if (1 == 0)
		{
		}
		PayloadActionKind result = op switch
		{
			5 => PayloadActionKind.ExtendedTap, 
			6 => PayloadActionKind.ExtendedKeyDown, 
			7 => PayloadActionKind.ExtendedKeyUp, 
			_ => PayloadActionKind.UnknownRaw, 
		};
		if (1 == 0)
		{
		}
		return result;
	}

	private static byte CheckedByte(int? value, string name)
	{
		return (byte)ClampChecked(value ?? throw new PayloadCodecException(name + " is required."), 0, 255, name);
	}

	private static int ClampChecked(int value, int min, int max, string name)
	{
		if (value < min || value > max)
		{
			throw new PayloadCodecException($"{name} must be between {min} and {max}.");
		}
		return value;
	}
}
