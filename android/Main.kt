package com.angeljon.riglab
import android.app.*
import android.os.Bundle
import android.graphics.*
import android.graphics.drawable.GradientDrawable
import android.view.*
import android.widget.*
import android.content.Intent
import android.net.Uri
import org.json.JSONArray
import java.net.URL
import kotlin.math.*

class Main: Activity() {
    val prefs by lazy { getSharedPreferences("rig",0) }
    val catalog by lazy { JSONArray(assets.open("catalog.json").bufferedReader().use{it.readText()}) }
    val sheet by lazy { assets.open("hardware.webp").use{BitmapFactory.decodeStream(it)} }
    val images=mutableMapOf<Int,Bitmap>()
    val selected by lazy { IntArray(8){prefs.getInt("part$it",0)} }
    val res=listOf("1080p","1440p","4K")
    val quality=listOf("Alta","Media","Ultra")
    var resolution=1
    var level=0
    var blue=false
    val accent get()=Color.parseColor(if(blue)"#50B9FF" else "#FF893E")
    lateinit var scroll:ScrollView
    lateinit var column:LinearLayout
    var status="Comprobando versión…"
    fun dp(n:Int)=(n*resources.displayMetrics.density).roundToInt()
    fun parts(i:Int)=catalog.getJSONObject(i).getJSONArray("parts")
    fun item(i:Int)=parts(i).getJSONObject(selected[i])
    fun title(i:Int)=catalog.getJSONObject(i).getString("name")
    fun text(s:String,size:Int=16,color:Int=Color.WHITE)=TextView(this).apply{
        text=s;textSize=size.toFloat();setTextColor(color);setPadding(dp(10),dp(8),dp(10),dp(8))
    }
    fun row()=LinearLayout(this).apply{gravity=Gravity.CENTER_VERTICAL}
    fun LinearLayout.cell(v:View){addView(v,LinearLayout.LayoutParams(0,-2,1f))}
    fun button(s:String,action:()->Unit)=Button(this).apply{
        text=s;isAllCaps=false;setTextColor(accent);setOnClickListener{action()}
        background=android.graphics.drawable.ColorDrawable(Color.rgb(31,36,42))
    }
    fun pick(i:Int){
        val labels=Array(parts(i).length()){parts(i).getJSONObject(it).getString("label")}
        AlertDialog.Builder(this).setTitle(title(i)).setSingleChoiceItems(labels,selected[i]){dialog,j->
            selected[i]=j
            prefs.edit().putInt("part$i",j).apply()
            if(i==6)resolution=item(i).getInt("value")
            dialog.dismiss();render()
        }.show()
    }
    fun render(){
        val pos=scroll.scrollY
        column.removeAllViews()
        column.addView(text("RigLab   /   1.1",26,accent))
        column.addView(row().apply{
            cell(button(if(blue)"Usar naranja" else "Usar azul"){blue=!blue;render()})
            cell(button("Reiniciar"){selected.fill(0);resolution=1;level=0;render()})
        })
        val state=prefs.edit().putBoolean("blue",blue).putInt("res",resolution).putInt("quality",level)
        for(i in 0..7){
            state.putInt("part$i",selected[i])
            val p=item(i)
            val image=p.getInt("image")
            val card=row().apply{
                background=GradientDrawable().apply{cornerRadius=dp(14).toFloat();setColor(Color.rgb(23,27,32))}
                setPadding(dp(9),dp(6),dp(9),dp(6))
                if(image>=0)addView(ImageView(this@Main).apply{
                    val w=sheet.width/3
                    setImageBitmap(images.getOrPut(image){Bitmap.createBitmap(sheet,image%3*w,image/3*w,w,w)})
                    colorFilter=ColorMatrixColorFilter(ColorMatrix().apply{setSaturation(0f)})
                },dp(72),dp(72))
                cell(LinearLayout(this@Main).apply{
                    orientation=LinearLayout.VERTICAL
                    addView(text(title(i),13,accent));addView(text(p.getString("label")))
                })
                addView(text("›",24,accent))
                setOnClickListener{pick(i)}
            }
            column.addView(card,LinearLayout.LayoutParams(-1,-2).apply{topMargin=dp(9)})
        }
        state.apply()
        val watts=item(0).getInt("watts")+item(1).getInt("watts")+80
        val need=ceil(watts*1.3/50).toInt()*50
        val lines=mutableListOf("Consumo estimado $watts W · Fuente sugerida $need W")
        if(item(3).getInt("value")<need)lines.add("Fuente inferior a la sugerida")
        val cpu=item(0).getString("label")
        if(cpu.startsWith("Ryzen") && (cpu[8]=='5')!=item(2).getString("label").contains("DDR4"))lines.add("RAM incompatible con el procesador")
        if(resolution>item(6).getInt("value"))lines.add("Supera la resolución del monitor")
        column.addView(text(lines.joinToString("\n"),15,accent))
        column.addView(text("FPS estimados",22))
        column.addView(row().apply{
            cell(button(res[resolution]){resolution=(resolution+1)%3;render()})
            cell(button(quality[level]){level=(level+1)%3;render()})
        })
        val games=listOf("Cyberpunk 2077","Fortnite DX12","Warzone","Forza Horizon 5","Red Dead Redemption 2","Counter-Strike 2","Valorant")
        val gpu=item(1).getDouble("value")*listOf(1.0,.7,.38)[resolution]*listOf(1.0,1.32,.77)[level]
        val fps=games.mapIndexed{i,name->
            val f=min(gpu*listOf(82,110,96,126,89,260,425)[i],item(0).getDouble("value")*listOf(152,235,184,225,164,365,520)[i])*(if(item(2).getInt("value")<16).76 else 1.0)
            "$name   ${(f*.85).roundToInt()}–${(f*1.15).roundToInt()} FPS"
        }
        fps.forEach{column.addView(text(it))}
        column.addView(button("Compartir configuración"){
            val list=(0..7).map{title(it)+": "+item(it).getString("label")}+lines+res[resolution]+quality[level]+fps
            startActivity(Intent.createChooser(Intent(Intent.ACTION_SEND).setType("text/plain").putExtra(Intent.EXTRA_TEXT,list.joinToString("\n")),null))
        })
        column.addView(text("Imágenes de referencia y estimaciones sin pruebas reales. Verifica la compatibilidad antes de comprar.\n$status",13,Color.LTGRAY))
        scroll.post{scroll.scrollTo(0,pos)}
    }
    fun block(){
        scroll.visibility=View.GONE
        AlertDialog.Builder(this).setTitle("Actualización obligatoria").setMessage("Instala la nueva APK de RigLab para continuar.")
            .setCancelable(false).setNegativeButton("Salir"){_,_->finish()}
            .setPositiveButton("Ver versión"){_,_->
                runCatching{startActivity(Intent(Intent.ACTION_VIEW,Uri.parse("https://github.com/AngelJon03/Configurar-Pc/releases/latest")))}
                finish()
            }.show()
    }
    override fun onCreate(state:Bundle?){
        super.onCreate(state)
        blue=prefs.getBoolean("blue",false)
        resolution=prefs.getInt("res",1);level=prefs.getInt("quality",0)
        column=LinearLayout(this).apply{orientation=LinearLayout.VERTICAL}
        scroll=ScrollView(this).apply{
            setBackgroundColor(Color.rgb(11,14,18));addView(column)
            setOnApplyWindowInsetsListener{v,i->v.setPadding(dp(12)+i.systemWindowInsetLeft,dp(12)+i.systemWindowInsetTop,dp(12)+i.systemWindowInsetRight,dp(12)+i.systemWindowInsetBottom);i}
        }
        setContentView(scroll)
        val code=packageManager.getPackageInfo(packageName,0).versionCode
        if(prefs.getInt("minimum",0)>code){block();return}
        render()
        Thread{
            val min=runCatching{
                val url=URL("https://raw.githubusercontent.com/AngelJon03/Configurar-Pc/main/minimum.txt")
                url.openConnection().apply{connectTimeout=5000;readTimeout=5000;useCaches=false}.getInputStream().bufferedReader().use{it.readLine().trim().toInt()}
            }.getOrNull()
            runOnUiThread{
                if(!isDestroyed&&!isFinishing){
                    if(min!=null&&min>code){
                        prefs.edit().putInt("minimum",min).apply();block()
                    }else{status=if(min==null)"Sin verificar actualizaciones" else "Al día";render()}
                }
            }
        }.start()
    }
}
