$ErrorActionPreference = 'Stop'
Add-Type @'
using System;
using System.Runtime.InteropServices;
public class Scheme {
 [StructLayout(LayoutKind.Sequential)]
 public struct HC { public uint size, flags; public IntPtr name; }
 [DllImport("user32.dll", EntryPoint="SystemParametersInfoW", ExactSpelling=true)]
 static extern bool Spi(uint action, uint size, ref HC hc, uint change);
 public static void Check() {
   HC hc = new HC();
   hc.size = (uint)Marshal.SizeOf(typeof(HC));
   bool ok = Spi(66, hc.size, ref hc, 0);
   Console.WriteLine("Success={0} size={1} flags={2} null={3}",ok,hc.size,hc.flags,hc.name==IntPtr.Zero);
   if(ok && hc.name!=IntPtr.Zero) Console.WriteLine("String length={0}",Marshal.PtrToStringUni(hc.name).Length);
 }
}
'@
[Scheme]::Check()
